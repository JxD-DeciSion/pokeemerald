#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "main.h"
#include "match_call.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "rng_call.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_search.h"
#include "rng_text.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/rematches.h"
#include "constants/songs.h"

#define ROW_NEXT         5
#define ROW_NAMES        6
#define ROW_FIRST_RESULT 7
#define RESULT_COUNT     11
#define VALUE_COLUMN     9
#define CALLER_COLUMN    30
#define OFFSET_DIGITS    2

enum {
    ITEM_CALL,
    ITEM_EGG,
    ITEM_RANGE,
    ITEM_COUNT
};

enum {
    CALL_NONE,    // There was no hit yet
    CALL_WAITING, // Nobody could call since the hit
    CALL_CHECKED,
};

// Choices for the call. All after them are callers.
enum {
    CALLER_ANY,
    CALLER_NOBODY,
    CALLER_FIRST
};

enum {
    EGG_ANY,
    EGG_YES,
    EGG_NO,
    EGG_CHOICE_COUNT
};

struct RngCall
{
    u8 state;
    u8 type;
    u16 seed;
    u32 target;
    u32 eggDifference;
    u32 endAdvances;    // After the last random number for the Egg
    u32 gap;            // From there to the first one for the call
    struct RngEggParents parents;
    u32 personality;    // Of the Egg that was received
    u32 chance;         // Out of 10
    u32 callerCount;
    u8 callers[REMATCH_SPECIAL_TRAINER_START];
};

struct Candidate
{
    s32 offset;
    u32 personality;
    u8 ivs[NUM_STATS];
    u8 caller;
};

static EWRAM_DATA struct RngCall sCall = {0};
static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sCaller = CALLER_ANY;
static EWRAM_DATA u8 sEgg = EGG_ANY;
static EWRAM_DATA u8 sRange = 0;
static EWRAM_DATA u8 sPage = 0;

static void Task_CallPage(u8 taskId);

static const u8 sRanges[] = {20, 50, 99, 5, 10}; // Starts with the first

static const u8 sText_Title[] = _("POKENAV CALL");
static const u8 sText_Target[] = _("TARGET");
static const u8 sText_NoHit[] = _("SET A TARGET FOR AN EGG AND WALK TO IT");
static const u8 sText_Any[] = _("ANY");
static const u8 sText_Nobody[] = _("NOBODY CALLED");
static const u8 sText_EggYes[] = _("THERE IS ONE");
static const u8 sText_EggNo[] = _("THERE IS NONE");
static const u8 sText_NoValue[] = _("-");
static const u8 sText_NoCallsYet[] = _("YOU CAN'T GET CALLS YET");
static const u8 sText_NextCheck[] = _("NEXT CHANCE FOR A CALL IN");
static const u8 sText_Steps[] = _("STEPS");
static const u8 sText_Minutes[] = _("MIN");
static const u8 sText_EggNames[] = _("OFF FRAME   NATURE  PID       CALLER");
static const u8 sText_IvNames[] = _("OFF FRAME   HP AT DF SA SD SP CALLER");
static const u8 sText_NoEgg[] = _("NO EGG");
static const u8 sText_Waiting[] = _("WALK ON UNTIL THE NEXT CHANCE");
static const u8 sText_NoCaller[] = _("NOBODY COULD CALL YOU THERE");
static const u8 sText_NoneFit[] = _("NO FRAME FITS. TRY A WIDER RANGE");
static const u8 sText_Fit[] = _("FRAMES FIT");
static const u8 sText_OneFits[] = _("FRAME FITS");
static const u8 sText_Help[] = _("CONTROL PAD:CHANGE  R:MORE  B:BACK");

static const u8 sItemNames[ITEM_COUNT][6] =
{
    [ITEM_CALL] = _("CALL"),
    [ITEM_EGG] = _("EGG"),
    [ITEM_RANGE] = _("RANGE"),
};

void RngCall_SetHit(u32 type, u32 target, u32 eggDifference, u32 endAdvances)
{
    sCall.state = CALL_WAITING;
    sCall.type = type;
    sCall.seed = gRngSeed;
    sCall.target = target;
    sCall.eggDifference = eggDifference;
    sCall.endAdvances = endAdvances;
    sCall.personality = gSaveBlock1Ptr->daycare.offspringPersonality;
    RngSearch_GetEggParents(&sCall.parents);
    sCaller = CALLER_ANY;
    sEgg = EGG_ANY;
    sPage = 0;
}

bool32 RngCall_BeginCheck(void)
{
    if (sCall.state == CALL_WAITING && sCall.seed == gRngSeed)
    {
        sCall.state = CALL_CHECKED;
        sCall.gap = RngHud_GetAdvances() - sCall.endAdvances;
        sCall.callerCount = GetMatchCallCallers(sCall.callers, &sCall.chance);
    }
    return TRUE;
}

static bool32 CouldAnybodyCall(void)
{
    return sCall.state == CALL_CHECKED && sCall.chance != 0 && sCall.callerCount != 0;
}

// See CheckMatchCallChance and SelectMatchCallTrainer
static u32 GetCaller(u32 state)
{
    if (!CouldAnybodyCall())
        return MATCH_CALL_NOBODY;

    state = ISO_RANDOMIZE1(state);
    if ((state >> 16) % 10 >= sCall.chance)
        return MATCH_CALL_NOBODY;
    state = ISO_RANDOMIZE1(state);
    return sCall.callers[(state >> 16) % sCall.callerCount];
}

static void GetCandidate(struct Candidate *candidate, s32 offset)
{
    u32 advances = sCall.target + offset;
    u32 state = RngHud_AdvancesToState(sCall.seed, advances);

    candidate->offset = offset;
    if (sCall.type == RNG_TYPE_EGG)
    {
        candidate->personality = RngSearch_GetEggPersonality(&sCall.parents, &state, advances - sCall.eggDifference);
    }
    else
    {
        candidate->personality = sCall.personality;
        RngSearch_GetEggIvs(&sCall.parents, &state, candidate->ivs);
    }
    candidate->caller = GetCaller(RngHud_AdvancesToState(state, sCall.gap));
}

static bool32 DoesCandidateFit(const struct Candidate *candidate)
{
    if (sEgg == EGG_YES && candidate->personality == 0)
        return FALSE;
    if (sEgg == EGG_NO && candidate->personality != 0)
        return FALSE;
    if (sCaller == CALLER_NOBODY)
        return candidate->caller == MATCH_CALL_NOBODY;
    if (sCaller >= CALLER_FIRST)
        return candidate->caller == sCall.callers[sCaller - CALLER_FIRST];
    return TRUE;
}

static bool32 IsItemEnabled(u32 item)
{
    switch (item)
    {
    case ITEM_CALL:
        return CouldAnybodyCall();
    case ITEM_EGG:
        return sCall.state != CALL_NONE && sCall.type == RNG_TYPE_EGG;
    default:
        return sCall.state != CALL_NONE;
    }
}

static u8 *AddCallerName(u8 *dest, u32 caller)
{
    u8 name[TRAINER_NAME_LENGTH + 1];

    GetMatchCallCallerName(caller, name);
    return RngText_AddString(dest, name);
}

static u8 *AddItemValue(u8 *dest, u32 item)
{
    if (!IsItemEnabled(item))
        return RngText_AddString(dest, sText_NoValue);

    switch (item)
    {
    case ITEM_CALL:
        if (sCaller == CALLER_ANY)
            return RngText_AddString(dest, sText_Any);
        if (sCaller == CALLER_NOBODY)
            return RngText_AddString(dest, sText_Nobody);
        return AddCallerName(dest, sCall.callers[sCaller - CALLER_FIRST]);
    case ITEM_EGG:
        if (sEgg == EGG_ANY)
            return RngText_AddString(dest, sText_Any);
        return RngText_AddString(dest, (sEgg == EGG_YES) ? sText_EggYes : sText_EggNo);
    default:
        *dest++ = CHAR_PLUS;
        *dest++ = CHAR_HYPHEN;
        return RngText_AddDecimal(dest, sRanges[sRange], OFFSET_DIGITS);
    }
}

static void DrawItem(u32 item)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 color = RNG_MENU_COLOR_TEXT;

    text[0] = CHAR_SPACE;
    if (item == sCursor)
    {
        text[0] = CHAR_GREATER_THAN;
        color = RNG_MENU_COLOR_SELECTED;
    }
    else if (!IsItemEnabled(item))
    {
        color = RNG_MENU_COLOR_DISABLED;
    }
    end = RngText_AddString(&text[1], sItemNames[item]);
    while (end < &text[VALUE_COLUMN])
        *end++ = CHAR_SPACE;
    end = AddItemValue(end, item);
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_FIRST_ITEM + item, text, color);
}

static void DrawNextCheck(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 minutes;

    if (!FlagGet(FLAG_HAS_MATCH_CALL))
    {
        RngMenu_DrawRow(ROW_NEXT, sText_NoCallsYet, RNG_MENU_COLOR_DISABLED);
        return;
    }

    end = RngText_AddString(text, sText_NextCheck);
    minutes = GetMinutesToMatchCallCheck();
    if (minutes != 0)
    {
        end = RngText_AddDecimal(end, minutes, 2);
        end = RngText_AddString(end, sText_Minutes);
    }
    else
    {
        end = RngText_AddDecimal(end, GetStepsToMatchCallCheck(), 2);
        end = RngText_AddString(end, sText_Steps);
    }
    *end = EOS;
    RngMenu_DrawRow(ROW_NEXT, text, RNG_MENU_COLOR_DISABLED);
}

static void DrawCandidate(u32 row, const struct Candidate *candidate)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;
    u32 color = RNG_MENU_COLOR_TEXT;

    *end++ = (candidate->offset < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    end = RngText_AddDecimal(end, abs(candidate->offset), OFFSET_DIGITS);
    end = RngText_AddDecimal(end, sCall.target + candidate->offset, 7);
    if (sCall.type == RNG_TYPE_EGG_IVS)
    {
        end = RngText_AddIvs(end, candidate->ivs);
    }
    else if (candidate->personality == 0)
    {
        end = RngText_AddString(end, sText_NoEgg);
        color = RNG_MENU_COLOR_DISABLED;
    }
    else
    {
        end = RngText_AddString(end, gNatureNamePointers[GetNatureFromPersonality(candidate->personality)]);
        while (end < &text[20])
            *end++ = CHAR_SPACE;
        end = RngText_AddHex(end, candidate->personality, 8);
        if (RngId_IsKnownShiny(candidate->personality))
            color = RNG_MENU_COLOR_SHINY;
    }
    while (end < &text[CALLER_COLUMN])
        *end++ = CHAR_SPACE;
    if (candidate->caller == MATCH_CALL_NOBODY)
        end = RngText_AddString(end, sText_NoValue);
    else
        end = AddCallerName(end, candidate->caller);
    *end = EOS;
    if (candidate->offset == 0)
        color = RNG_MENU_COLOR_SELECTED;
    RngMenu_DrawRow(row, text, color);
}

static void DrawInfo(u32 count)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;

    if (sCall.state == CALL_WAITING)
    {
        end = RngText_AddString(end, sText_Waiting);
    }
    else if (!CouldAnybodyCall())
    {
        end = RngText_AddString(end, sText_NoCaller);
    }
    else if (count == 0)
    {
        end = RngText_AddString(end, sText_NoneFit);
    }
    else
    {
        end = RngText_AddDecimal(end, count, 3);
        end = RngText_AddString(end, (count == 1) ? sText_OneFits : sText_Fit);
    }
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, text, RNG_MENU_COLOR_TEXT);
}

// Those that are closest to the target come first
static void DrawCandidates(void)
{
    struct Candidate candidate;
    u32 i;
    u32 count = 0;
    u32 first = sPage * RESULT_COUNT;

    for (i = 0; i <= sRanges[sRange] * 2; i++)
    {
        s32 offset = (i + 1) / 2;

        if (i & 1)
            offset = -offset;
        if (offset < 0 && sCall.target < -offset)
            continue;
        GetCandidate(&candidate, offset);
        if (!DoesCandidateFit(&candidate))
            continue;
        if (count >= first && count < first + RESULT_COUNT)
            DrawCandidate(ROW_FIRST_RESULT + count - first, &candidate);
        count++;
    }

    if (count <= first && sPage != 0)
    {
        // After the last page
        sPage = 0;
        DrawCandidates();
        return;
    }
    DrawInfo(count);
}

static void DrawPage(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 i;

    RngMenu_ClearPage();
    end = RngText_AddString(text, sText_Title);
    if (sCall.state != CALL_NONE)
    {
        end = RngText_AddString(end, sText_Target);
        end = RngText_AddDecimal(end, sCall.target, 7);
    }
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, RNG_MENU_COLOR_TEXT);
    for (i = 0; i < ITEM_COUNT; i++)
        DrawItem(i);
    DrawNextCheck();
    if (sCall.state == CALL_NONE)
    {
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_NoHit, RNG_MENU_COLOR_TEXT);
    }
    else
    {
        RngMenu_DrawRow(ROW_NAMES, (sCall.type == RNG_TYPE_EGG) ? sText_EggNames : sText_IvNames, RNG_MENU_COLOR_DISABLED);
        DrawCandidates();
    }
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_Help, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void ChangeCaller(s32 change)
{
    // The list also has trainers who live here and wouldn't call
    do
    {
        sCaller = RngMenu_Cycle(sCaller, CALLER_FIRST + sCall.callerCount, change);
    } while (sCaller >= CALLER_FIRST && sCall.callers[sCaller - CALLER_FIRST] == MATCH_CALL_NOBODY);
}

static void ChangeItem(s32 change)
{
    if (!IsItemEnabled(sCursor))
        return;

    switch (sCursor)
    {
    case ITEM_CALL:
        ChangeCaller(change);
        break;
    case ITEM_EGG:
        sEgg = RngMenu_Cycle(sEgg, EGG_CHOICE_COUNT, change);
        break;
    case ITEM_RANGE:
        sRange = RngMenu_Cycle(sRange, ARRAY_COUNT(sRanges), change);
        break;
    }
    sPage = 0;
    PlaySE(SE_SELECT);
    DrawPage();
}

void RngCall_OpenPage(u8 taskId)
{
    // Loading the game without a reset changes the seed
    if (sCall.seed != gRngSeed)
        sCall.state = CALL_NONE;
    DrawPage();
    gTasks[taskId].func = Task_CallPage;
}

static void Task_CallPage(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngMenu_ReturnToFilters(taskId);
    }
    else if (JOY_NEW(R_BUTTON) && sCall.state != CALL_NONE)
    {
        PlaySE(SE_SELECT);
        sPage++;
        DrawPage();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, ITEM_COUNT, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawPage();
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
    {
        ChangeItem((gMain.newAndRepeatedKeys & DPAD_LEFT) ? -1 : 1);
    }
}
