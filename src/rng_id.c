#include "global.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_plan.h"
#include "rng_search.h"
#include "rng_timer.h"
#include "rtc.h"

// Tells the target from whatever is in EWRAM after turning on the game
#define TARGET_MAGIC 0x44494E52

// Advances from confirming the name or closing the last text until the Random() call for the ID
#define TID_DELAY 24
#define SID_DELAY 74

// Advances that it takes at least to get from the main menu to confirming the name,
// and from there to the last text of the speech
#define MIN_TID_WAIT 5400
#define MIN_SID_WAIT 1800

// When any TID is fine, only use those that have the wanted SID within a minute
#define SHORT_SID_WAIT (MIN_SID_WAIT + 3600)
#define LONG_SID_WAIT  655360 // About 3 hours

// After missing the SID, the next chance is at least this far away
#define NEXT_CHANCE_WAIT 300
#define MISSED_AFTER     (SID_DELAY + 250) // The target has to stay until the ID is decided

#define ADVANCES_PER_CHECK 32

// Lines on which the search has to stop so that the frame can still be finished in time
#define SEARCH_END_LINE   125
#define SEARCH_LAST_LINE  159

#define NEXT(state) ISO_RANDOMIZE1(state)

enum {
    STAGE_TID,
    STAGE_SID,
    STAGE_DONE,
};

struct RngIdTarget
{
    u32 magic;
    struct RngIdFilter filter;
    u32 tidAdvances;
    u16 tid;
    bool8 active;
    struct RngKept kept;
    struct RngPlanSettings planSettings;
    struct RngPlannedShinies plannedShinies;
};

struct SidSearch
{
    u32 state;     // After 'advances' advances
    u32 advances;
    u16 tid;
    bool8 running;
    bool8 found;
};

struct IdSearch
{
    struct RngIdResult results[RNG_ID_MAX_RESULTS];
    u8 resultCount;
    bool8 finished;
    bool8 sidKnown;
    u32 state;     // After 'advances' advances
    u32 advances;
    struct SidSearch sid;
};

static EWRAM_DATA ALIGNED(4) struct RngIdTarget sTarget = {0};
static EWRAM_DATA struct IdSearch sSearch = {0};
static EWRAM_DATA struct SidSearch sNextSid = {0}; // For the TID that the player got
static EWRAM_DATA u8 sStage = STAGE_TID;
static EWRAM_DATA u8 sChosenMode = RNG_MODE_EASY; // Until the save file has it

static u32 Advance(u32 state, u32 advances);

void RngId_ResetEwram(void)
{
    u32 start = (u32)&sTarget;
    u32 end = start + sizeof(sTarget);

    CpuFill32(0, (void *)EWRAM_START, start - EWRAM_START);
    CpuFill32(0, (void *)end, EWRAM_END - end);
    if (sTarget.magic != TARGET_MAGIC)
        CpuFill32(0, &sTarget, sizeof(sTarget));
    sTarget.magic = TARGET_MAGIC;
}

bool32 RngId_IsClockMode(void)
{
    return gPokemonStoragePtr->rngTarget.mode == RNG_MODE_CLOCK;
}

void RngId_SetClockMode(bool32 enabled)
{
    gPokemonStoragePtr->rngTarget.mode = enabled ? RNG_MODE_CLOCK : RNG_MODE_EASY;
}

u32 RngId_GetStartSeed(void)
{
    return (gPokemonStoragePtr->rngTarget.mode == RNG_MODE_SEED) ? gPokemonStoragePtr->rngTarget.startSeed : 0;
}

void RngId_SetStartSeed(u32 seed)
{
    gPokemonStoragePtr->rngTarget.mode = (seed != 0) ? RNG_MODE_SEED : RNG_MODE_EASY;
    gPokemonStoragePtr->rngTarget.startSeed = seed;
}

static u32 GetClockSeconds(void)
{
    struct SiiRtcInfo rtc;
    u32 seconds;

    RtcGetInfo(&rtc);
    seconds = RtcGetDayCount(&rtc) * HOURS_PER_DAY;
    seconds = (seconds + ConvertBcdToBinary(rtc.hour)) * MINUTES_PER_HOUR;
    seconds = (seconds + ConvertBcdToBinary(rtc.minute)) * SECONDS_PER_MINUTE;
    return seconds + ConvertBcdToBinary(rtc.second);
}

u32 RngId_GetSecondsToClockSeed(u32 seed)
{
    u32 now = GetClockSeconds();
    u32 high = HIHALF(now);
    u32 next = high << 16 | (high ^ seed);

    // Each seed comes once in 65536 seconds
    if (next < now)
    {
        high++;
        next = high << 16 | (high ^ seed);
    }
    return next - now;
}

void RngId_SeedOnContinue(void)
{
    u32 seconds;

    if (RngId_GetStartSeed() != 0)
        SeedRng(RngId_GetStartSeed());
    if (!RngId_IsClockMode())
        return;

    seconds = GetClockSeconds();
    // The seed has 16 bits like in the original, so that other RNG tools can be used with it
    SeedRng(HIHALF(seconds) ^ LOHALF(seconds));
}

u32 RngId_GetTrainerId(void)
{
    return T1_READ_32(gSaveBlock2Ptr->playerTrainerId);
}

bool32 RngId_IsShiny(u32 personality)
{
    return IsShinyOtIdPersonality(RngId_GetTrainerId(), personality);
}

u16 RngId_GetTid(void)
{
    return LOHALF(RngId_GetTrainerId());
}

u16 RngId_GetSid(void)
{
    return HIHALF(RngId_GetTrainerId());
}

void RngId_ChooseMode(u32 mode)
{
    sChosenMode = mode;
}

struct RngKept *RngId_GetKept(void)
{
    return &sTarget.kept;
}

struct RngPlanSettings *RngPlan_GetSettings(void)
{
    return &sTarget.planSettings;
}

struct RngPlannedShinies *RngId_GetPlannedShinies(void)
{
    return &sTarget.plannedShinies;
}

struct RngIdFilter *RngId_GetFilter(void)
{
    return &sTarget.filter;
}

bool32 RngId_IsFilterEmpty(void)
{
    return !sTarget.filter.hasTid && !RngId_NeedsSid();
}

bool32 RngId_NeedsSid(void)
{
    return sTarget.filter.hasSid || sTarget.filter.hasPid;
}

bool32 RngId_IsWantedPidShiny(u32 trainerId)
{
    return sTarget.filter.hasPid && GET_SHINY_VALUE(trainerId, sTarget.filter.pid) < SHINY_ODDS;
}

static u32 Advance(u32 state, u32 advances)
{
    u32 mult = ISO_RANDOMIZE1(1) - ISO_RANDOMIZE1(0);
    u32 add = ISO_RANDOMIZE1(0);

    // mult and add always describe a power of 2 of advances in one step
    for (; advances != 0; advances >>= 1)
    {
        if (advances & 1)
            state = state * mult + add;
        add *= mult + 1;
        mult *= mult;
    }
    return state;
}

static void StartSidSearch(struct SidSearch *search, u32 tid, u32 advances)
{
    search->tid = tid;
    search->advances = advances;
    search->state = Advance(tid, advances);
    search->running = TRUE;
    search->found = FALSE;
}

static void RunSidSearch(struct SidSearch *search, u32 limit)
{
    const struct RngIdFilter *filter = &sTarget.filter;
    u32 pidXor = (filter->pid >> 16) ^ (filter->pid & 0xFFFF) ^ search->tid;
    u32 state = search->state;
    u32 i;

    for (i = 0; i < ADVANCES_PER_CHECK; i++)
    {
        u32 next = NEXT(state);
        u32 sid = next >> 16;

        if ((!filter->hasSid || sid == filter->sid)
         && (!filter->hasPid || (sid ^ pidXor) < SHINY_ODDS))
        {
            search->found = TRUE;
            break;
        }
        state = next;
    }
    search->state = state;
    search->advances += i;
    if (search->found || search->advances > limit)
        search->running = FALSE;
}

static u32 GetFoundSid(const struct SidSearch *search)
{
    return NEXT(search->state) >> 16;
}

void RngId_StartSearch(void)
{
    memset(&sSearch, 0, sizeof(sSearch));
    // If this is too late for a target, it can still be reached after the next reset
    sSearch.advances = RngHud_StateToAdvances(gRngValue) + MIN_TID_WAIT;
    sSearch.state = Advance(0, sSearch.advances);
}

void RngId_ClearResults(void)
{
    sSearch.resultCount = 0;
}

static void AddResult(u32 tid)
{
    struct RngIdResult *result = &sSearch.results[sSearch.resultCount++];

    result->tid = tid;
    result->tidAdvances = sSearch.advances;
    if (RngId_NeedsSid())
    {
        result->sid = GetFoundSid(&sSearch.sid);
        result->sidAdvances = sSearch.sid.advances;
    }
}

static void SearchTids(void)
{
    u32 i;

    for (i = 0; i < ADVANCES_PER_CHECK; i++)
    {
        u32 next = NEXT(sSearch.state);
        u32 tid = next >> 16;

        if (!sTarget.filter.hasTid || tid == sTarget.filter.tid)
        {
            if (!RngId_NeedsSid())
            {
                AddResult(tid);
            }
            else if (!sSearch.sidKnown)
            {
                StartSidSearch(&sSearch.sid, tid, MIN_SID_WAIT);
                return;
            }
            else
            {
                if (sSearch.sid.found)
                    AddResult(tid);
                // It's always the same one if the TID is
                sSearch.sidKnown = sTarget.filter.hasTid;
            }
        }
        sSearch.state = next;
        sSearch.advances++;
        if (sSearch.resultCount == RNG_ID_MAX_RESULTS)
            return;
    }
}

bool32 RngId_RunSearch(void)
{
    u32 line;

    do
    {
        if (sSearch.finished || sSearch.resultCount == RNG_ID_MAX_RESULTS)
            return FALSE;

        if (sSearch.sid.running)
        {
            RunSidSearch(&sSearch.sid, sTarget.filter.hasTid ? LONG_SID_WAIT : SHORT_SID_WAIT);
            if (!sSearch.sid.running)
            {
                sSearch.sidKnown = TRUE;
                if (sTarget.filter.hasTid && !sSearch.sid.found)
                    sSearch.finished = TRUE;
            }
        }
        else
        {
            SearchTids();
            if (sSearch.advances > RNG_SEARCH_LIMIT)
                sSearch.finished = TRUE;
        }
        line = REG_VCOUNT;
    } while (line < SEARCH_END_LINE || line > SEARCH_LAST_LINE);

    return TRUE;
}

u32 RngId_GetProgress(void)
{
    return sSearch.advances;
}

u32 RngId_GetResultCount(void)
{
    return sSearch.resultCount;
}

const struct RngIdResult *RngId_GetResult(u32 index)
{
    return &sSearch.results[index];
}

void RngId_SetTarget(const struct RngIdResult *result)
{
    sTarget.tid = result->tid;
    sTarget.tidAdvances = result->tidAdvances;
    sTarget.active = TRUE;
}

void RngId_SetTargetFrame(u32 advances)
{
    sTarget.tid = NEXT(Advance(0, advances)) >> 16;
    sTarget.tidAdvances = advances;
    sTarget.active = TRUE;
}

u32 RngId_GetTargetFrame(void)
{
    return sTarget.tidAdvances;
}

void RngId_ClearTarget(void)
{
    sTarget.active = FALSE;
}

bool32 RngId_IsTargetSet(void)
{
    return sTarget.active;
}

// There is nothing left to aim for once the TID is decided, if any SID will do
bool32 RngId_IsTargetVisible(void)
{
    return RngId_IsTargetSet() && (sStage == STAGE_TID || (sStage == STAGE_SID && RngId_NeedsSid()));
}

void RngId_StartNaming(void)
{
    sStage = STAGE_TID;
}

void RngId_StartSpeech(u16 tid)
{
    sStage = STAGE_SID;
    sNextSid.found = FALSE;
    sNextSid.running = FALSE;
    if (RngId_IsTargetSet() && RngId_NeedsSid())
        StartSidSearch(&sNextSid, tid, MIN_SID_WAIT);
}

void RngId_FinishNewGame(void)
{
    sStage = STAGE_DONE;
    gPokemonStoragePtr->rngTarget.mode = sChosenMode;
    sChosenMode = RNG_MODE_EASY;
    RngPlan_StartNewGame(RngId_GetTrainerId());
    RngTimer_CopyToSave();
    if (sTarget.kept.hasSettings)
    {
        gPokemonStoragePtr->rngTarget.settings = sTarget.kept.settings;
        gPokemonStoragePtr->rngTarget.filterExtra = sTarget.kept.filterExtra;
    }
}

bool32 RngId_IsAimingForSid(void)
{
    return sStage == STAGE_SID;
}

void RngId_UpdateTarget(u32 advances)
{
    u32 line;

    if (sStage != STAGE_SID || !RngId_IsTargetSet())
        return;

    if (sNextSid.found && (s32)(advances - (sNextSid.advances - SID_DELAY)) > MISSED_AFTER)
        StartSidSearch(&sNextSid, sNextSid.tid, advances + NEXT_CHANCE_WAIT);

    while (sNextSid.running)
    {
        RunSidSearch(&sNextSid, RNG_SEARCH_LIMIT);
        line = REG_VCOUNT;
        if (line >= SEARCH_END_LINE && line <= SEARCH_LAST_LINE)
            break;
    }
}

bool32 RngId_GetTarget(u32 *advances, u16 *id)
{
    if (!RngId_IsTargetSet())
        return FALSE;

    switch (sStage)
    {
    case STAGE_TID:
        *advances = sTarget.tidAdvances;
        *id = sTarget.tid;
        // The TID of a rejected name is the seed now
        return gRngSeed == 0;
    case STAGE_SID:
        *advances = sNextSid.advances;
        *id = GetFoundSid(&sNextSid);
        return sNextSid.found;
    default:
        return FALSE;
    }
}

u32 RngId_GetDelay(void)
{
    return (sStage == STAGE_SID) ? SID_DELAY : TID_DELAY;
}
