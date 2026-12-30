#include "global.h"
#include "daycare.h"
#include "main.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "rng_battle.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_search.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "sprite.h"
#include "constants/characters.h"
#include "constants/rgb.h"

// The display is made of rows of 32x8 sprites that are written to VRAM and OAM directly.
// It uses the last OAM entries and OBJ tiles, which the sprite system doesn't reach on the
// screens that call RngHud_Draw. If the tiles do get allocated the display hides itself.

#define SPRITE_WIDTH      32
#define SPRITES_PER_ROW   (DISPLAY_WIDTH / SPRITE_WIDTH + 1)
#define TILES_PER_SPRITE  (SPRITE_WIDTH / TILE_WIDTH)
#define TILES_PER_ROW     (SPRITES_PER_ROW * TILES_PER_SPRITE)

#define FIRST_TILE        (TOTAL_OBJ_TILE_COUNT - ROW_COUNT * TILES_PER_ROW)
#define FIRST_OAM         (128 - ROW_COUNT * SPRITES_PER_ROW)

#define COLOR_BG          1
#define COLOR_TEXT        2

#define PALETTE_NONE      0xFF

#define TOGGLE_HOLD       R_BUTTON
#define TOGGLE_PRESS      SELECT_BUTTON

#define ADVANCES_PER_SECOND 60

// Anything longer isn't a reaction to the last button press
#define MAX_DELAY         1800

// The rest is waited for without returning to the main loop
#define DELAY_REST        8

#define MAX_LOG_OFFSET    30000
#define MAX_SHOWN_OFFSET  9999

// Longer differences between advances wouldn't fit into the calculations with signs
#define MAX_DIFFERENCE    1000000000

// From confirming the choice
#define STARTER_DELAY     1

enum {
    ROW_RNG,
    ROW_TARGET,
    ROW_HIT,
    ROW_IVS,
    ROW_COUNT
};

struct RngHit
{
    bool8 exists;
    bool8 hasTarget;
    bool8 isShiny;
    u8 type;
    u32 advances;
    u32 personality;
    s32 offset;         // From the target
    bool8 hasOldTarget; // A new target was set since then
    u8 ivs[NUM_STATS];  // In the order of gRngIvOrder
};

static EWRAM_DATA struct RngHit sHit = {0};
static EWRAM_DATA u8 sPendingType = 0;
static EWRAM_DATA u32 sPendingAdvances = 0;
static EWRAM_DATA u32 sPressAdvances = 0;     // At the last press of A
static EWRAM_DATA u32 sStepAdvances = 0;      // At the last press of the D-Pad
static EWRAM_DATA bool8 sIsHitByStep = FALSE;
static EWRAM_DATA u32 sDelayPress = 0;        // The press of A that the fixed delay is counted from
static EWRAM_DATA u16 sFixedDelay = 0;        // Or 0
static EWRAM_DATA bool8 sIsPartyMenu = FALSE;
static EWRAM_DATA bool8 sFindingEgg = FALSE;
static EWRAM_DATA u32 sFindingEggDifference = 0;
static EWRAM_DATA bool8 sIsNewGame = FALSE;   // Before the game starts, there is another target
static EWRAM_DATA u8 sTop = 0;               // Y coordinate of the first row
static EWRAM_DATA bool8 sDrawn = FALSE;       // RngHud_Draw ran in this main loop iteration
static EWRAM_DATA bool8 sVisible = FALSE;     // Whether VBlank should show the display
static EWRAM_DATA u8 sPaletteNum = 0;
static EWRAM_DATA bool8 sDrawing = FALSE;     // sTiles is being changed
static EWRAM_DATA u8 sRowsShown = 0;          // Bitfield of rows
static EWRAM_DATA u8 sRowsDrawn = 0;          // Same, but still being drawn
static EWRAM_DATA u8 sRowsToCopy = 0;         // Bitfield of rows whose tiles have to go to VRAM
static EWRAM_DATA u8 sText[ROW_COUNT][RNG_TEXT_COLUMNS] = {0}; // What sTiles currently shows
static EWRAM_DATA u32 sTiles[ROW_COUNT][TILES_PER_ROW * TILE_SIZE_4BPP / sizeof(u32)] = {0};

static const u8 sText_Adv[] = _("ADV");
static const u8 sText_Seed[] = _("SEED");
static const u8 sText_Rng[] = _("RNG");
static const u8 sText_Target[] = _("TARGET");
static const u8 sText_Hit[] = _("HIT");
static const u8 sText_Pid[] = _("PID");
static const u8 sText_Sum[] = _("SUM");
static const u8 sText_NotShiny[] = _("NOT SHINY");
static const u8 sText_WaitForSid[] = _("WAIT FOR THE SID");
static const u8 sText_Shiny[] = _("SHINY");
static const u8 sText_Ivs[] = _("IV");
static const u8 sText_Off[] = _("OFF");
static const u8 sText_NoEgg[] = _("NO EGG");
static const u8 sText_PressA[] = _("A:"); // The colon also keeps the German version from translating it as a word
static const u8 sText_Now[] = _("NOW");
static const u8 sText_Passed[] = _("PASSED");
static const u8 sText_OtherSeed[] = _("OTHER SEED");
static const u8 sText_SearchAgain[] = _("SEARCH AGAIN");
static const u8 sText_Searching[] = _("SEARCHING");
static const u8 sText_Steps[] = _("STEPS");
static const u8 sText_Tid[] = _("TID");
static const u8 sText_Sid[] = _("SID");

u32 RngHud_StateToAdvances(u32 state)
{
    // Walk through the bits from lowest to highest. The lowest n bits of the state repeat
    // every 2^n advances, so each bit of the state decides one bit of the result.
    // mult and add always describe 2^i advances in one step.
    u32 mult = ISO_RANDOMIZE1(1) - ISO_RANDOMIZE1(0);
    u32 add = ISO_RANDOMIZE1(0);
    u32 current = 0;
    u32 advances = 0;
    u32 bit;

    for (bit = 1; bit != 0; bit <<= 1)
    {
        if ((current ^ state) & bit)
        {
            current = current * mult + add;
            advances |= bit;
        }
        add *= mult + 1;
        mult *= mult;
    }
    return advances;
}

u32 RngHud_AdvancesToState(u32 seed, u32 advances)
{
    u32 mult = ISO_RANDOMIZE1(1) - ISO_RANDOMIZE1(0);
    u32 add = ISO_RANDOMIZE1(0);

    for (; advances != 0; advances >>= 1)
    {
        if (advances & 1)
            seed = seed * mult + add;
        add *= mult + 1;
        mult *= mult;
    }
    return seed;
}

u32 RngHud_GetAdvances(void)
{
    u32 advances = RngHud_StateToAdvances(gRngValue);

    if (gRngSeed != 0)
        advances -= RngHud_StateToAdvances(gRngSeed);
    return advances;
}

u32 RngHud_GetEggDifference(void)
{
    u32 difference;
    u16 savedIme = REG_IME;

    // VBlank changes both
    REG_IME = 0;
    difference = RngHud_GetAdvances() - gMain.vblankCounter2;
    REG_IME = savedIme;
    return difference;
}

u32 RngHud_GetPressAdvances(void)
{
    return sPressAdvances;
}

void RngHud_StartDelay(u32 delay)
{
    sDelayPress = sPressAdvances;
    sFixedDelay = delay;
}

bool32 RngHud_IsDelayAlmostOver(void)
{
    return RngHud_GetAdvances() - sDelayPress >= sFixedDelay - DELAY_REST;
}

void RngHud_FinishDelay(u32 rolls)
{
    if (sFixedDelay == 0)
        return;

    // Leaves the RNG locked, so that nothing comes in between
    LockRngFromVBlank();
    while (RngHud_GetAdvances() - sDelayPress < sFixedDelay - rolls)
    {
        UnlockRngFromVBlank();
        LockRngFromVBlank();
    }
}

void RngHud_EndDelay(void)
{
    UnlockRngFromVBlank();
    sFixedDelay = 0;
}

void RngHud_SkipTo(u32 advances)
{
    u16 savedIme = REG_IME;

    // VBlank changes both
    REG_IME = 0;
    // An Egg depends on this counter too, so the target for one stays the same
    gMain.vblankCounter2 += advances - RngHud_GetAdvances();
    gRngValue = RngHud_AdvancesToState(gRngSeed, advances);
    REG_IME = savedIme;
}

static struct RngKept *GetKeptOffset(void)
{
    struct RngKept *kept = RngId_GetKept();
    u32 trainerId = T1_READ_32(gSaveBlock2Ptr->playerTrainerId);

    // It's in the save file, but also survives a reset without saving
    if (kept->offsetOwner != trainerId)
    {
        kept->offsetOwner = trainerId;
        kept->advOffset = gPokemonStoragePtr->rngTarget.advOffset;
    }
    return kept;
}

u32 RngHud_GetOffset(void)
{
    return GetKeptOffset()->advOffset;
}

void RngHud_ApplyOffset(void)
{
    u32 offset = RngHud_GetOffset();

    gPokemonStoragePtr->rngTarget.advOffset = offset;
    if (offset != 0)
        RngHud_SkipTo(offset);
}

void RngHud_SetOffset(u32 offset)
{
    GetKeptOffset()->advOffset = offset;
    RngHud_ApplyOffset();
}

// Positive if 'to' comes after 'from'
static s32 GetDifference(u32 to, u32 from)
{
    if (to >= from)
        return min(to - from, MAX_DIFFERENCE);
    return -(s32)min(from - to, MAX_DIFFERENCE);
}

void RngHud_SetTarget(u32 type, u32 advances, bool32 fromReset)
{
    struct RngTarget *target = &gPokemonStoragePtr->rngTarget;

    target->active = TRUE;
    target->type = type;
    target->advances = advances;
    target->seed = fromReset ? RngId_GetStartSeed() : gRngSeed;
    target->eggDifference = RngHud_GetEggDifference();
    sHit.hasOldTarget = TRUE;
}

void RngHud_ClearTarget(void)
{
    gPokemonStoragePtr->rngTarget.active = FALSE;
    sHit.hasOldTarget = TRUE;
}

bool32 RngHud_ArePeoplePaused(void)
{
    return gPokemonStoragePtr->rngTarget.active && gPokemonStoragePtr->rngTarget.type == RNG_TYPE_EGG;
}

u32 RngHud_GetDelay(u32 type)
{
    switch (type)
    {
    case RNG_TYPE_STARTER:
        return STARTER_DELAY;
    case RNG_TYPE_GRASS:
    case RNG_TYPE_SURF:
        return sIsPartyMenu ? SWEET_SCENT_PARTY_DELAY : SWEET_SCENT_DELAY;
    case RNG_TYPE_ROCK_SMASH:
        return sIsPartyMenu ? ROCK_SMASH_PARTY_DELAY : ROCK_SMASH_DELAY;
    case RNG_TYPE_OLD_ROD:
    case RNG_TYPE_GOOD_ROD:
    case RNG_TYPE_SUPER_ROD:
        return FISHING_DELAY;
    }

    // The others are learned from the last attempt
    if (RngId_GetKept()->delays[type] != 0)
        return RngId_GetKept()->delays[type];
    return gPokemonStoragePtr->rngTarget.delays[type];
}

void RngHud_BeginHit(u32 type)
{
    LockRngFromVBlank();
    sPendingType = type;
    sPendingAdvances = RngHud_GetAdvances();
    sIsHitByStep = FALSE;
}

void RngHud_SetHitByStep(void)
{
    sIsHitByStep = TRUE;
}

void RngHud_CancelHit(void)
{
    UnlockRngFromVBlank();
}

static void LearnReaction(u32 press, u32 bestPress)
{
    u32 finalSignal = bestPress - RngTimer_GetLead();

    // The player is correcting the signal by hand. If the average changed at the same time,
    // the same shift would lead to another result on each attempt.
    if (RngTimer_GetLead() == RngTimer_GetReaction())
        RngTimer_AddReaction(press - finalSignal);
}

static void FinishHit(u32 personality)
{
    struct RngTarget *target = &gPokemonStoragePtr->rngTarget;
    u32 delay;

    if (sPendingType != RNG_TYPE_EGG)
        UnlockRngFromVBlank();

    sHit.exists = TRUE;
    sHit.type = sPendingType;
    sHit.advances = sPendingAdvances;
    sHit.personality = personality;
    sHit.hasTarget = target->active && target->type == sPendingType && target->seed == gRngSeed;
    sHit.offset = GetDifference(sPendingAdvances, target->advances);
    sHit.hasOldTarget = FALSE;

    // The last press of A had nothing to do with it
    if (sIsHitByStep)
        return;

    // It's longer ago if smashing a rock led to something else than an encounter
    if (sFixedDelay != 0 && sPendingAdvances - sDelayPress <= sFixedDelay)
    {
        if (sHit.hasTarget)
            LearnReaction(sDelayPress, target->advances - sFixedDelay);
        return;
    }

    // Eggs are about when to start walking, which isn't a reaction
    if (sHit.hasTarget && sPendingType != RNG_TYPE_EGG)
        LearnReaction(sPressAdvances, target->advances - RngHud_GetDelay(sPendingType));

    // Remember how long it took from the button press, for the countdown
    if (sPendingType == RNG_TYPE_EGG)
        delay = sPendingAdvances - sStepAdvances;
    else
        delay = sPendingAdvances - sPressAdvances;
    if (delay <= MAX_DELAY && sPendingType != RNG_TYPE_STARTER)
    {
        target->delays[sPendingType] = delay;
        RngId_GetKept()->delays[sPendingType] = delay;
    }
}

static void AddToLog(u32 species)
{
    struct RngLogEntry entry;

    entry.advances = sHit.advances;
    entry.offset = min(max(sHit.offset, -MAX_LOG_OFFSET), MAX_LOG_OFFSET);
    entry.species = species;
    entry.type = sHit.type;
    entry.nature = GetNatureFromPersonality(sHit.personality);
    entry.isShiny = sHit.isShiny;
    entry.hasTarget = sHit.hasTarget;
    RngLog_Add(&entry);
}

void RngHud_EndHit(struct Pokemon *mon)
{
    u32 i;

    FinishHit(GetMonData(mon, MON_DATA_PERSONALITY));
    sHit.isShiny = RngId_IsShiny(sHit.personality);
    for (i = 0; i < NUM_STATS; i++)
        sHit.ivs[i] = GetMonData(mon, gRngIvOrder[i]);
    AddToLog(GetMonData(mon, MON_DATA_SPECIES));
    RngList_HandleHit(sHit.type, sHit.advances);
}

void RngHud_EndEggHit(u32 personality)
{
    FinishHit(personality);
    sHit.isShiny = personality != 0 && RngId_IsShiny(personality);
    if (personality != 0)
        AddToLog(GetDaycareEggSpecies(personality));

    // There can't be another Egg until this one is picked up
    if (personality != 0 && gPokemonStoragePtr->rngTarget.type == RNG_TYPE_EGG)
        gPokemonStoragePtr->rngTarget.active = FALSE;
}

void RngHud_EndIdHit(u32 trainerId)
{
    u32 target;
    u16 id;

    UnlockRngFromVBlank();

    sHit.exists = TRUE;
    sHit.type = sPendingType;
    sHit.advances = sPendingAdvances;
    sHit.personality = trainerId;
    sHit.isShiny = sPendingType == RNG_HIT_SID && RngId_IsWantedPidShiny(trainerId);
    sHit.hasTarget = RngId_GetTarget(&target, &id);
    if (sHit.hasTarget)
    {
        sHit.offset = sPendingAdvances - target;
        sHit.hasOldTarget = FALSE;
        LearnReaction(sPressAdvances, target - RngId_GetDelay());
    }
}

// Advances until the button has to be pressed
static s32 GetAdvancesToPress(u32 advances)
{
    const struct RngTarget *target = &gPokemonStoragePtr->rngTarget;

    return GetDifference(target->advances, advances) - RngHud_GetDelay(target->type);
}

static bool32 IsTargetValid(void)
{
    const struct RngTarget *target = &gPokemonStoragePtr->rngTarget;

    return target->active
        && target->type < RNG_TYPE_COUNT
        && target->seed == gRngSeed
        && (target->type != RNG_TYPE_EGG || target->eggDifference == RngHud_GetEggDifference());
}

// Until the final signal. Returns FALSE if there is nothing to count down to
static bool32 GetRemaining(u32 advances, s32 *remaining)
{
    u32 target;
    u16 id;

    if (sIsNewGame)
    {
        if (!RngId_GetTarget(&target, &id))
            return FALSE;
        *remaining = target - RngId_GetDelay() - advances - RngTimer_GetLead();
        return TRUE;
    }

    if (RngBattle_IsShown())
        return RngBattle_GetRemaining(advances, remaining);
    if (!IsTargetValid())
        return FALSE;
    *remaining = GetAdvancesToPress(advances) - RngTimer_GetLead();
    return TRUE;
}

static void Hide(void);

void RngHud_Update(void)
{
    u32 advances = RngHud_GetAdvances();
    s32 remaining = 0;
    bool32 hasTarget;

    // Hide the display once a screen stops drawing it. Lag frames don't get here,
    // so it doesn't flicker on those.
    if (!sDrawn)
        Hide();
    sDrawn = FALSE;

    if (JOY_NEW(A_BUTTON))
        sPressAdvances = advances;
    if (JOY_NEW(DPAD_ANY))
        sStepAdvances = advances;

    if ((gMain.heldKeysRaw & TOGGLE_HOLD) && (gMain.newKeysRaw & TOGGLE_PRESS))
    {
        gPokemonStoragePtr->rngTarget.hideDisplay ^= TRUE;
        // Don't also use the registered item
        gMain.newKeys &= ~TOGGLE_PRESS;
        gMain.newAndRepeatedKeys &= ~TOGGLE_PRESS;
    }

    if (gMain.inBattle)
        RngBattle_Update(advances);
    if (!RngTimer_IsTraining() && gSaveBlock1Ptr != NULL)
    {
        hasTarget = GetRemaining(advances, &remaining);
        RngTimer_Update(hasTarget, remaining);
    }
}

// Only draws the characters that changed since the last time
static void DrawRow(u32 row, const u8 *text)
{
    u32 i;

    if (sText[row][0] == 0)
        CpuFastFill8(COLOR_BG | (COLOR_BG << 4), sTiles[row], sizeof(sTiles[row]));

    for (i = 0; i < RNG_TEXT_COLUMNS; i++)
    {
        u8 c = CHAR_SPACE;

        if (*text != EOS)
            c = *text++;

        // CHAR_SPACE is 0, so remember it as something else to tell it from an unused row
        if (c == CHAR_SPACE)
            c = EOS;

        if (sText[row][i] != c)
        {
            sText[row][i] = c;
            RngText_DrawChar(sTiles[row], i, c, COLOR_TEXT, COLOR_BG);
            sRowsToCopy |= 1 << row;
        }
    }
    sRowsDrawn |= 1 << row;
}

// Whenever a map is loaded or a person on it moves, the advances and the VBlank counter move apart.
// Every Egg is another one from then on, so look for the next one that matches the last search.
static void UpdateEggTarget(u32 advances)
{
    const struct RngTarget *target = &gPokemonStoragePtr->rngTarget;
    u32 difference = RngHud_GetEggDifference();

    if (!target->active || target->type != RNG_TYPE_EGG || target->seed != gRngSeed
     || (target->eggDifference == difference && GetAdvancesToPress(advances) > -ADVANCES_PER_SECOND))
    {
        sFindingEgg = FALSE;
        return;
    }

    if (!sFindingEgg || sFindingEggDifference != difference)
    {
        sFindingEgg = FALSE;
        // The filter is lost when the game is turned off
        if (RngSearch_GetFilter()->type != RNG_TYPE_EGG || RngSearch_Restart() != RNG_SEARCH_OK)
            return;
        sFindingEgg = TRUE;
        sFindingEggDifference = difference;
    }

    RngSearch_Run();
    if (RngSearch_GetResultCount() != 0)
    {
        RngHud_SetTarget(RNG_TYPE_EGG, RngSearch_GetResult(0)->advances, FALSE);
        sFindingEgg = FALSE;
    }
}

static void DrawRngRow(u32 advances)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Adv);
    end = RngText_AddDecimal(end, advances, 10);
    end = RngText_AddString(end, sText_Seed);
    end = RngText_AddHex(end, gRngSeed, 4);
    end = RngText_AddString(end, sText_Rng);
    end = RngText_AddHex(end, gRngValue, 8);
    *end = EOS;
    DrawRow(ROW_RNG, text);
}

static u8 *AddRemaining(u8 *dest, s32 remaining)
{
    if (remaining > 0)
        return RngText_AddTime(dest, remaining + ADVANCES_PER_SECOND - 1); // Rounded up
    else if (remaining > -(s32)RngTimer_GetInterval())
        return RngText_AddString(dest, sText_Now);
    else
        return RngText_AddString(dest, sText_Passed);
}

// With the shift of the signals, if there is one
static u8 *AddTargetFrame(u8 *dest, u32 target)
{
    dest = RngText_AddAdvances(dest, target);
    if (RngTimer_GetLead() != RngTimer_GetReaction())
        dest = RngTimer_AddShift(dest - 1);
    return dest;
}

static void DrawIdTargetRow(u32 advances)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    s32 remaining;
    u32 target;
    u16 id;

    end = RngText_AddString(text, sText_Target);
    if (GetRemaining(advances, &remaining))
    {
        RngId_GetTarget(&target, &id);
        end = AddTargetFrame(end, target);
        end = RngText_AddString(end, RngId_IsAimingForSid() ? sText_Sid : sText_Tid);
        end = RngText_AddDecimal(end, id, 5);
        end = AddRemaining(end, remaining);
    }
    else if (RngId_IsAimingForSid())
    {
        end = RngText_AddString(end, sText_Searching);
    }
    else
    {
        end = RngText_AddString(end, sText_OtherSeed);
    }
    *end = EOS;
    DrawRow(ROW_TARGET, text);
}

static void DrawTargetRow(u32 advances)
{
    const struct RngTarget *target = &gPokemonStoragePtr->rngTarget;
    u8 text[RNG_TEXT_COLUMNS * 2];
    u8 *end;

    end = RngText_AddString(text, sText_Target);
    if (sFindingEgg)
        end = RngText_AddString(end, sText_Searching);
    else
        end = AddTargetFrame(end, target->advances);

    // When to press the button for it. This isn't about a button for Eggs that are laid
    if (IsTargetValid() && target->type != RNG_TYPE_EGG && RngHud_GetDelay(target->type) != 0
     && target->advances > RngHud_GetDelay(target->type) && !RngText_IsWide(target->advances))
    {
        end = RngText_AddString(end, sText_PressA);
        end = RngText_AddAdvances(end, target->advances - RngHud_GetDelay(target->type));
    }

    if (sFindingEgg)
    {
        end = RngText_AddString(end, sText_Steps);
        end = RngText_AddDecimal(end, GetStepsToEggCheck(), 3);
    }
    else if (IsTargetValid())
    {
        end = AddRemaining(end, GetAdvancesToPress(advances) - RngTimer_GetLead());
        if (target->type == RNG_TYPE_EGG)
        {
            end = RngText_AddString(end, sText_Steps);
            end = RngText_AddDecimal(end, GetStepsToEggCheck(), 3);
        }
    }
    else if (target->seed != gRngSeed)
    {
        end = RngText_AddString(end, sText_OtherSeed);
    }
    else
    {
        // An Egg target from before a reset
        end = RngText_AddString(end, sText_SearchAgain);
    }
    *end = EOS;
    DrawRow(ROW_TARGET, text);
}

static void DrawBattleRow(u32 advances)
{
    u8 text[RNG_TEXT_COLUMNS * 2];

    *RngBattle_AddText(text, advances) = EOS;
    DrawRow(ROW_TARGET, text);
}

static u8 *AddOffset(u8 *dest)
{
    if (!sHit.hasTarget)
        return dest;

    dest = RngText_AddString(dest, sText_Off);
    dest[-1] = (sHit.offset < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    return RngText_AddDecimal(dest, min(abs(sHit.offset), MAX_SHOWN_OFFSET), 4);
}

// The TID alone is only half of it
static bool32 IsSidMissing(void)
{
    return sIsNewGame && sHit.exists && sHit.type == RNG_HIT_TID && RngId_IsAimingForSid() && RngId_IsTargetVisible();
}

static void DrawIdHitRow(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Hit);
    if (IsSidMissing())
    {
        end = RngText_AddString(end, sText_Tid);
        end = RngText_AddDecimal(end, sHit.personality & 0xFFFF, 5);
        end = AddOffset(end);
        end = RngText_AddString(end, sText_WaitForSid);
        end[-1] = EOS;
        DrawRow(ROW_HIT, text);
        return;
    }
    end = RngText_AddDecimal(end, sHit.advances, 7);
    end = RngText_AddString(end, sText_Tid);
    end = RngText_AddDecimal(end, sHit.personality & 0xFFFF, 5);
    if (sHit.type == RNG_HIT_SID)
    {
        end = RngText_AddString(end, sText_Sid);
        end = RngText_AddDecimal(end, sHit.personality >> 16, 5);
    }
    if (!sHit.isShiny)
        end = AddOffset(end);
    *end = EOS;
    DrawRow(ROW_HIT, text);
    if (!sHit.isShiny && (sHit.type != RNG_HIT_SID || !RngId_GetFilter()->hasPid))
        return;

    end = RngText_AddString(text, sText_Pid);
    end = RngText_AddHex(end, RngId_GetFilter()->pid, 8);
    end = RngText_AddString(end, sHit.isShiny ? sText_Shiny : sText_NotShiny);
    if (sHit.isShiny)
        end = AddOffset(end);
    *end = EOS;
    DrawRow(ROW_IVS, text);
}

static void DrawHitRows(void)
{
    u8 text[RNG_TEXT_COLUMNS * 2];
    u8 *end;

    end = RngText_AddString(text, sText_Hit);
    end = RngText_AddDecimal(end, sHit.advances, RngText_IsWide(sHit.advances) ? 10 : 8);
    if (sHit.type == RNG_TYPE_EGG && sHit.personality == 0)
    {
        end = RngText_AddString(end, sText_NoEgg);
    }
    else
    {
        end = RngText_AddString(end, sText_Pid);
        end = RngText_AddHex(end, sHit.personality, 8);
        if (sHit.isShiny)
            end = RngText_AddString(end, sText_Shiny);
        if (RngSearch_TypeHasIvs(sHit.type))
        {
            // There isn't enough space for everything
            if (!(sHit.isShiny && RngText_IsWide(sHit.advances)))
                end = RngText_AddString(end, sText_Sum);
            end = RngText_AddIvTotal(end, sHit.ivs);
        }
    }
    *end = EOS;
    DrawRow(ROW_HIT, text);

    end = text;
    if (RngSearch_TypeHasIvs(sHit.type))
    {
        end = RngText_AddString(end, sText_Ivs);
        end = RngText_AddIvs(end, sHit.ivs);
    }
    if (sHit.type != RNG_TYPE_EGG || sHit.personality != 0)
        end = RngText_AddString(end, gNatureNamePointers[GetNatureFromPersonality(sHit.personality)]);
    end = AddOffset(end);
    *end = EOS;
    DrawRow(ROW_IVS, text);
}

static bool32 AreTilesFree(void)
{
    u32 i;

    // The sprite system allocates from the front, so checking one tile per sprite is enough
    for (i = FIRST_TILE; i < TOTAL_OBJ_TILE_COUNT; i += TILES_PER_SPRITE)
    {
        if (SpriteTileAllocBitmapOp(i, 2))
            return FALSE;
    }
    return TRUE;
}

static u32 FindFreePalette(void)
{
    s32 i;

    for (i = 15; i >= gReservedSpritePaletteCount; i--)
    {
        if (GetSpritePaletteTagByPaletteNum(i) == TAG_NONE)
            return i;
    }
    return PALETTE_NONE;
}

// Until the next hit or target
static bool32 WasTargetHit(void)
{
    return sHit.exists && sHit.hasTarget && !sHit.hasOldTarget && sHit.offset == 0 && !IsSidMissing();
}

static u16 GetBgColor(void)
{
    switch (RngTimer_GetSignal())
    {
    case RNG_SIGNAL_TICK:
        return RGB(20, 4, 0);
    case RNG_SIGNAL_FINAL:
        return RGB(0, 18, 0);
    default:
        if (WasTargetHit())
            return RGB(31, 25, 5);
        return RGB(3, 3, 6);
    }
}

static u16 GetTextColor(void)
{
    // White can't be read on gold
    if (RngTimer_GetSignal() == RNG_SIGNAL_NONE && WasTargetHit())
        return RGB(4, 3, 1);
    return RGB_WHITE;
}

// This goes through the buffers that VBlank copies anyway. If the display was only added after
// that copy, it would flicker on frames where VBlank is slow.
static void UpdateBuffers(void)
{
    u32 row, i;
    u32 y = sTop;
    struct OamData *oam = &gMain.oamBuffer[FIRST_OAM];

    for (row = 0; row < ROW_COUNT; row++)
    {
        if (!(sRowsShown & (1 << row)))
            continue;

        for (i = 0; i < SPRITES_PER_ROW; i++, oam++)
        {
            // Leave the fourth halfword alone, it belongs to the affine matrices
            u16 *attrs = (u16 *)oam;

            attrs[0] = y | (ST_OAM_H_RECTANGLE << 14);
            attrs[1] = (i * SPRITE_WIDTH) | (ST_OAM_SIZE_1 << 14);
            attrs[2] = (FIRST_TILE + row * TILES_PER_ROW + i * TILES_PER_SPRITE) | (sPaletteNum << 12);
        }
        y += TILE_HEIGHT;
    }
    for (; oam < &gMain.oamBuffer[ARRAY_COUNT(gMain.oamBuffer)]; oam++)
        ((u16 *)oam)[0] = ST_OAM_AFFINE_ERASE << 8;

    gPlttBufferFaded[OBJ_PLTT_ID(sPaletteNum) + COLOR_BG] = GetBgColor();
    gPlttBufferFaded[OBJ_PLTT_ID(sPaletteNum) + COLOR_TEXT] = GetTextColor();
}

static void Hide(void)
{
    u32 i;

    if (!sVisible)
        return;

    sVisible = FALSE;
    for (i = FIRST_OAM; i < ARRAY_COUNT(gMain.oamBuffer); i++)
        ((u16 *)&gMain.oamBuffer[i])[0] = ST_OAM_AFFINE_ERASE << 8;
}

static void Draw(void)
{
    u32 paletteNum;

    sDrawn = TRUE;

    if (sIsNewGame)
        RngId_UpdateTarget(RngHud_GetAdvances());
    else if (!gMain.inBattle)
    {
        UpdateEggTarget(RngHud_GetAdvances());
        RngList_Update(RngHud_GetAdvances());
    }

    paletteNum = FindFreePalette();
    if (gPokemonStoragePtr->rngTarget.hideDisplay || paletteNum == PALETTE_NONE || !AreTilesFree())
    {
        Hide();
        return;
    }

    // If VBlank happens while drawing, it still shows the previous state
    sDrawing = TRUE;
    sRowsDrawn = 0;
    // The top of the screen is needed for the health boxes in battle, and what matters there is the hit
    if (!gMain.inBattle)
    {
        u32 advances = RngHud_GetAdvances();

        DrawRngRow(advances);
        if (sIsNewGame && RngId_IsTargetVisible())
            DrawIdTargetRow(advances);
        else if (!sIsNewGame && gPokemonStoragePtr->rngTarget.active)
            DrawTargetRow(advances);
    }
    else if (RngBattle_IsShown())
    {
        DrawBattleRow(RngHud_GetAdvances());
    }
    if (gMain.inBattle && !RngBattle_IsInBattleScreen())
        ; // It would cover the first items in the bag
    else if (sHit.exists && sHit.type >= RNG_TYPE_COUNT)
        DrawIdHitRow();
    else if (sHit.exists)
        DrawHitRows();

    // Another screen may have overwritten the tiles
    if (!sVisible)
        sRowsToCopy = sRowsDrawn;
    sRowsShown = sRowsDrawn;
    sPaletteNum = paletteNum;
    sVisible = TRUE;
    UpdateBuffers();
    sDrawing = FALSE;
}

void RngHud_Draw(void)
{
    sIsNewGame = FALSE;
    sIsPartyMenu = FALSE;
    sTop = 0;
    Draw();
}

void RngHud_DrawPartyMenu(void)
{
    sIsNewGame = FALSE;
    sIsPartyMenu = TRUE;
    sTop = 0;
    Draw();
}

void RngHud_DrawNewGame(bool32 atBottom)
{
    sIsNewGame = TRUE;
    sTop = atBottom ? DISPLAY_HEIGHT - 2 * TILE_HEIGHT : 0; // Nothing can be hit yet, so there are two rows
    Draw();
}

bool32 RngHud_IsVisible(void)
{
    return sVisible;
}

void RngHud_VBlank(void)
{
    u32 row;

    if (!sVisible)
        return;

    ((u16 *)OBJ_PLTT)[sPaletteNum * 16 + COLOR_BG] = GetBgColor();
    ((u16 *)OBJ_PLTT)[sPaletteNum * 16 + COLOR_TEXT] = GetTextColor();

    if (sDrawing)
        return;

    for (row = 0; row < ROW_COUNT; row++)
    {
        if (sRowsToCopy & (1 << row))
            CpuFastCopy(sTiles[row], (void *)(OBJ_VRAM0 + (FIRST_TILE + row * TILES_PER_ROW) * TILE_SIZE_4BPP), sizeof(sTiles[row]));
    }
    sRowsToCopy = 0;
}
