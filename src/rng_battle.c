#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_main.h"
#include "battle_script_commands.h"
#include "comfort.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "menu.h"
#include "pokemon.h"
#include "random.h"
#include "rng_battle.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/characters.h"
#include "constants/items.h"

#define NEXT(state) ISO_RANDOMIZE1(state)

// The next target has to be at least this many advances after the delay
#define MIN_WAIT 180

// A target is replaced this many advances after it's too late for it
#define PASSED_WAIT 120

// Several good advances in a row are easier to hit, so prefer them if there are any soon enough
#define WANTED_WINDOW 5
#define PATIENCE      7200 // About a minute in battle

// Advances to calculate per frame
#define SPEED_BALL    160
#define SPEED_PICKUP  48
#define SPEED_POKERUS 256

// How often to check if something changed in the meantime
#define CHECK_INTERVAL 16

// If this is how long it took, then it wasn't about the last button press
#define MAX_DELAY 3600

#define POKERUS_LOOP_LIMIT 64

// For a message of any length with COMFORT_INSTANT_TEXT
#define INSTANT_MESSAGE_DELAY 4

enum {
    STATE_NONE,       // Not in this battle
    STATE_SEARCHING,
    STATE_FOUND,
    STATE_ALWAYS,
    STATE_IMPOSSIBLE,
};

// Everything besides the RNG that decides about it
struct Conditions
{
    u8 tool;
    u8 delayType;
    u16 item;                    // The ball, or the wanted item from Pickup
    u32 shakeOdds;               // Out of 65536 for each shake
    u8 pickupCount;
    u8 pickupLevels[PARTY_SIZE]; // Of those that can pick something up
    u8 validMons;                // Bitfields of the party for Pokérus
    u8 newMons;
};

struct RngBattle
{
    u8 state;
    u8 window;           // Number of good advances in a row, with the target in the middle
    u16 seed;
    u32 target;
    struct Conditions conditions;
    u32 advances;        // The search has got to here
    u32 rngState;
    u32 firstAdvance;
    u32 streak;          // Good advances right before
    u32 bestStart;
    u32 bestWindow;
};

static EWRAM_DATA struct RngBattle sBattle = {0};
static EWRAM_DATA u8 sCheckTimer = 0;
static EWRAM_DATA bool8 sHasUsedBall = FALSE;
static EWRAM_DATA bool8 sIsQuickBall = FALSE; // It was thrown from the action menu
static EWRAM_DATA u32 sFrameAdvances = 0;    // When the buttons were read
static EWRAM_DATA u32 sBallAdvances = 0;     // When it was chosen
static EWRAM_DATA u32 sPendingAdvances = 0;
static EWRAM_DATA u8 sPendingKind = 0;

// Without the message, see GetMessageDelay. Used until the first time that it happens in the game.
static const u16 sDefaultDelays[RNG_BATTLE_DELAY_COUNT] =
{
    [RNG_BATTLE_DELAY_BALL] = 108,
    [RNG_BATTLE_DELAY_SAFARI_BALL] = 20,
    [RNG_BATTLE_DELAY_PICKUP] = 96,
    [RNG_BATTLE_DELAY_POKERUS] = 178,
    [RNG_BATTLE_DELAY_QUICK_BALL] = 20,
};

static const u8 sText_Searching[] = _("SEARCHING");
static const u8 sText_Always[] = _("CAN'T FAIL");
static const u8 sText_NoPickup[] = _("NOBODY CAN PICK THAT UP");
static const u8 sText_NoPokerus[] = _("EVERYONE HAS HAD IT");
static const u8 sText_Pickup[] = _("PICKUP");
static const u8 sText_Pokerus[] = _("POKERUS");
static const u8 sText_Now[] = _("NOW");
static const u8 sText_Passed[] = _("PASSED");
static const u8 sText_Frames[] = _("OK:"); // Followed by the size of the window

u32 RngBattle_GetTool(void)
{
    return RngId_GetKept()->battleTool;
}

void RngBattle_ChangeTool(s32 change)
{
    RngId_GetKept()->battleTool = RngMenu_Cycle(RngId_GetKept()->battleTool, RNG_BATTLE_COUNT, change);
}

u16 RngBattle_GetPickupItem(void)
{
    return RngId_GetKept()->pickupItem;
}

static bool32 IsDuplicatePickupItem(u32 index)
{
    u32 i;

    for (i = 0; i < index; i++)
    {
        if (GetPickupItemByIndex(i) == GetPickupItemByIndex(index))
            return TRUE;
    }
    return FALSE;
}

void RngBattle_ChangePickupItem(s32 change)
{
    u32 count = 0;
    u32 current = 0;

    while (GetPickupItemByIndex(count) != ITEM_NONE)
    {
        if (GetPickupItemByIndex(count) == RngBattle_GetPickupItem() && !IsDuplicatePickupItem(count))
            current = count + 1;
        count++;
    }

    // 0 is for any item
    do
    {
        current = RngMenu_Cycle(current, count + 1, change);
    } while (current != 0 && IsDuplicatePickupItem(current - 1));
    RngId_GetKept()->pickupItem = (current != 0) ? GetPickupItemByIndex(current - 1) : ITEM_NONE;
}

bool32 RngBattle_IsInBattleScreen(void)
{
    return gMain.vblankCallback == VBlankCB_Battle;
}

// The battle itself uses a random number on each frame in addition to the usual one
static u32 GetAdvancesPerFrame(void)
{
    return RngBattle_IsInBattleScreen() ? 2 : 1;
}

// "PLAYER used BALL!" is printed before the ball is thrown, so its length and the text speed matter too
static u32 GetMessageDelay(u32 type, u32 ball)
{
    static const u8 sText_Used[] = _(" used\n!");

    if (type != RNG_BATTLE_DELAY_BALL && type != RNG_BATTLE_DELAY_SAFARI_BALL && type != RNG_BATTLE_DELAY_QUICK_BALL)
        return 0;
    if (Comfort_IsOn(COMFORT_INSTANT_TEXT))
        return INSTANT_MESSAGE_DELAY;
    return (StringLength(gSaveBlock2Ptr->playerName) + StringLength(sText_Used) + StringLength(GetItemName(ball)))
         * GetPlayerTextSpeedDelay() * 2;
}

static u32 GetDelay(const struct Conditions *conditions)
{
    u32 delay = RngId_GetKept()->battleDelays[conditions->delayType];

    if (delay == 0)
        delay = sDefaultDelays[conditions->delayType];
    return delay + GetMessageDelay(conditions->delayType, conditions->item);
}

static bool32 GetBallConditions(struct Conditions *conditions)
{
    struct RngKept *kept = RngId_GetKept();
    u32 target = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
    u32 odds;

    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_WALLY_TUTORIAL | BATTLE_TYPE_FIRST_BATTLE) || gBattleOutcome != 0)
        return FALSE;
    if (gBattleMons[target].hp == 0 || gBattleMons[target].maxHP == 0)
        return FALSE;

    conditions->delayType = RNG_BATTLE_DELAY_BALL;
    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
    {
        conditions->item = ITEM_SAFARI_BALL;
        conditions->delayType = RNG_BATTLE_DELAY_SAFARI_BALL;
    }
    else if (RngBattle_IsInBattleScreen() && Comfort_GetQuickBall() != ITEM_NONE)
    {
        conditions->item = Comfort_GetQuickBall();
        conditions->delayType = RNG_BATTLE_DELAY_QUICK_BALL;
    }
    else
    {
        // Follow what the player chooses in the bag
        if (!RngBattle_IsInBattleScreen() && gSpecialVar_ItemId >= FIRST_BALL && gSpecialVar_ItemId <= LAST_BALL)
            kept->ball = gSpecialVar_ItemId;
        if (kept->ball < FIRST_BALL || kept->ball > LAST_BALL)
            kept->ball = ITEM_POKE_BALL;
        conditions->item = kept->ball;
    }

    odds = GetCatchOdds(conditions->item, target);
    if (conditions->item == ITEM_MASTER_BALL || odds > 254)
        conditions->shakeOdds = 0x10000;
    else
        conditions->shakeOdds = GetShakeOdds(odds);
    return TRUE;
}

static bool32 GetPickupConditions(struct Conditions *conditions)
{
    u32 i;

    if (gBattleTypeFlags & (BATTLE_TYPE_SAFARI | BATTLE_TYPE_WALLY_TUTORIAL | BATTLE_TYPE_FIRST_BATTLE))
        return FALSE;

    conditions->delayType = RNG_BATTLE_DELAY_PICKUP;
    conditions->item = RngBattle_GetPickupItem();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (CanMonPickUpItem(&gPlayerParty[i]))
            conditions->pickupLevels[conditions->pickupCount++] = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
    }
    return TRUE;
}

static bool32 GetPokerusConditions(struct Conditions *conditions)
{
    u32 i;

    conditions->delayType = RNG_BATTLE_DELAY_POKERUS;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) || GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            continue;
        conditions->validMons |= 1 << i;
        if (!CheckPartyHasHadPokerus(gPlayerParty, 1 << i))
            conditions->newMons |= 1 << i;
    }
    return TRUE;
}

// FALSE if there is nothing to count down to in this battle
static bool32 GetConditions(struct Conditions *conditions)
{
    memset(conditions, 0, sizeof(*conditions));
    conditions->tool = RngBattle_GetTool();
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return FALSE;

    switch (conditions->tool)
    {
    case RNG_BATTLE_CATCH:
        return GetBallConditions(conditions);
    case RNG_BATTLE_PICKUP:
        return GetPickupConditions(conditions);
    case RNG_BATTLE_POKERUS:
        return GetPokerusConditions(conditions);
    default:
        return FALSE;
    }
}

static bool32 AreConditionsEqual(const struct Conditions *a, const struct Conditions *b)
{
    u32 i;

    for (i = 0; i < sizeof(*a); i++)
    {
        if (((const u8 *)a)[i] != ((const u8 *)b)[i])
            return FALSE;
    }
    return TRUE;
}

static bool32 IsPossible(const struct Conditions *conditions)
{
    u32 i, roll;

    if (conditions->tool == RNG_BATTLE_POKERUS)
        return conditions->newMons != 0;
    if (conditions->tool != RNG_BATTLE_PICKUP)
        return TRUE;

    for (i = 0; i < conditions->pickupCount; i++)
    {
        for (roll = 0; roll < 100; roll++)
        {
            if (conditions->item == ITEM_NONE || GetPickupItemFromRoll(roll, conditions->pickupLevels[i]) == conditions->item)
                return TRUE;
        }
    }
    return FALSE;
}

// See Cmd_handleballthrow
static bool32 IsBallGood(const struct Conditions *conditions, u32 state)
{
    u32 i;

    for (i = 0; i < BALL_3_SHAKES_SUCCESS; i++)
    {
        state = NEXT(state);
        if (state >> 16 >= conditions->shakeOdds)
            return FALSE;
    }
    return TRUE;
}

// See Cmd_pickup
static bool32 IsPickupGood(const struct Conditions *conditions, u32 state)
{
    u32 i;

    for (i = 0; i < conditions->pickupCount; i++)
    {
        state = NEXT(state);
        if ((state >> 16) % 10 != 0)
            continue;
        if (conditions->item == ITEM_NONE)
            return TRUE;
        state = NEXT(state);
        if (GetPickupItemFromRoll((state >> 16) % 100, conditions->pickupLevels[i]) == conditions->item)
            return TRUE;
    }
    return FALSE;
}

// See RandomlyGivePartyPokerus
static bool32 IsPokerusGood(const struct Conditions *conditions, u32 state)
{
    u32 roll, i;

    state = NEXT(state);
    roll = state >> 16;
    if (roll != 0x4000 && roll != 0x8000 && roll != 0xC000)
        return FALSE;

    for (i = 0; i < POKERUS_LOOP_LIMIT; i++)
    {
        state = NEXT(state);
        roll = 1 << ((state >> 16) % PARTY_SIZE);
        if (conditions->validMons & roll)
            return (conditions->newMons & roll) != 0;
    }
    return FALSE;
}

static bool32 IsGood(const struct Conditions *conditions, u32 state)
{
    switch (conditions->tool)
    {
    case RNG_BATTLE_CATCH:
        return IsBallGood(conditions, state);
    case RNG_BATTLE_PICKUP:
        return IsPickupGood(conditions, state);
    default:
        return IsPokerusGood(conditions, state);
    }
}

static void StartSearch(const struct Conditions *conditions, u32 advances)
{
    sBattle.conditions = *conditions;
    sBattle.seed = gRngSeed;
    sBattle.streak = 0;
    sBattle.bestWindow = 0;
    sBattle.firstAdvance = advances + GetDelay(conditions) + MIN_WAIT;
    sBattle.advances = sBattle.firstAdvance;
    sBattle.rngState = RngHud_AdvancesToState(gRngSeed, sBattle.advances);

    if (conditions->tool == RNG_BATTLE_CATCH && conditions->shakeOdds > 0xFFFF)
        sBattle.state = STATE_ALWAYS;
    else if (!IsPossible(conditions))
        sBattle.state = STATE_IMPOSSIBLE;
    else
        sBattle.state = STATE_SEARCHING;
}

// With two advances per frame, only every second one can be hit
static bool32 IsSkipped(u32 advances)
{
    return sBattle.conditions.delayType != RNG_BATTLE_DELAY_BALL
        && ((sBattle.target - GetDelay(&sBattle.conditions) - advances) & 1);
}

// The middle of the window, or the advance after it. Returns FALSE if none of them can be hit
static bool32 AimAtWindow(u32 advances)
{
    sBattle.target = sBattle.bestStart + (sBattle.window - 1) / 2;
    if (!IsSkipped(advances))
        return TRUE;
    if (sBattle.window == 1)
        return FALSE;
    sBattle.target++;
    return TRUE;
}

static void RunSearch(u32 advances)
{
    u32 count;

    if (sBattle.conditions.tool == RNG_BATTLE_CATCH)
        count = SPEED_BALL;
    else if (sBattle.conditions.tool == RNG_BATTLE_PICKUP)
        count = SPEED_PICKUP;
    else
        count = SPEED_POKERUS;

    for (; count != 0; count--)
    {
        if (IsGood(&sBattle.conditions, sBattle.rngState))
            sBattle.streak++;
        else
            sBattle.streak = 0;
        sBattle.rngState = NEXT(sBattle.rngState);
        sBattle.advances++;

        if (sBattle.streak > sBattle.bestWindow)
        {
            sBattle.bestWindow = sBattle.streak;
            sBattle.bestStart = sBattle.advances - sBattle.streak;
        }
        if (sBattle.bestWindow >= WANTED_WINDOW
         || (sBattle.bestWindow != 0 && sBattle.advances - sBattle.firstAdvance >= PATIENCE))
        {
            sBattle.window = sBattle.bestWindow;
            if (!AimAtWindow(advances))
            {
                sBattle.bestWindow = 0;
                continue;
            }
            sBattle.state = STATE_FOUND;
            return;
        }
    }
}

static bool32 IsTargetOver(u32 advances)
{
    s32 late = advances + GetDelay(&sBattle.conditions) - sBattle.target;

    // While the ball is on its way, the target stays
    if (sHasUsedBall)
        return FALSE;
    if (sBattle.conditions.delayType == RNG_BATTLE_DELAY_BALL)
        return late > PASSED_WAIT;

    // Something else took an odd number of advances, like a frame that took too long
    if (late < 0 && IsSkipped(advances) && !AimAtWindow(advances))
        return TRUE;

    if (sBattle.conditions.delayType == RNG_BATTLE_DELAY_QUICK_BALL)
        return late > PASSED_WAIT;

    // Unlike for those balls, there is no telling whether it was the last button press until it happens
    return (s32)(advances - sBattle.target) > PASSED_WAIT;
}

void RngBattle_Update(u32 advances)
{
    struct Conditions conditions;

    sFrameAdvances = advances;
    if (RngBattle_GetTool() == RNG_BATTLE_OFF)
    {
        sBattle.state = STATE_NONE;
        return;
    }

    // The conditions of a ball that is on its way stay, even if the next one would be another kind
    if (sCheckTimer++ % CHECK_INTERVAL == 0 && !sHasUsedBall)
    {
        if (!GetConditions(&conditions))
        {
            sBattle.state = STATE_NONE;
            return;
        }
        if (sBattle.state == STATE_NONE || sBattle.seed != gRngSeed || !AreConditionsEqual(&conditions, &sBattle.conditions))
            StartSearch(&conditions, advances);
    }

    if (sBattle.state == STATE_FOUND && IsTargetOver(advances))
    {
        conditions = sBattle.conditions;
        StartSearch(&conditions, advances);
    }
    if (sBattle.state == STATE_SEARCHING)
        RunSearch(advances);
}

bool32 RngBattle_IsShown(void)
{
    return gMain.inBattle && sBattle.state != STATE_NONE;
}

// In frames
static s32 GetFramesToPress(u32 advances)
{
    return (s32)(sBattle.target - GetDelay(&sBattle.conditions) - advances) / (s32)GetAdvancesPerFrame();
}

bool32 RngBattle_GetRemaining(u32 advances, s32 *remaining)
{
    if (sBattle.state != STATE_FOUND || sHasUsedBall)
        return FALSE;

    // A ball is thrown from the bag, where the time goes by at another speed
    if (sBattle.conditions.delayType == RNG_BATTLE_DELAY_BALL && RngBattle_IsInBattleScreen())
        return FALSE;
    // And a quick ball can't be thrown from there
    if (sBattle.conditions.delayType == RNG_BATTLE_DELAY_QUICK_BALL && !RngBattle_IsInBattleScreen())
        return FALSE;
    // There is nothing to pick up before winning
    if (sBattle.conditions.tool == RNG_BATTLE_PICKUP && gBattleMons[GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT)].hp != 0)
        return FALSE;

    *remaining = GetFramesToPress(advances) - RngTimer_GetLead();
    return TRUE;
}

u8 *RngBattle_AddText(u8 *dest, u32 advances)
{
    s32 remaining;

    if (sBattle.conditions.tool == RNG_BATTLE_CATCH || sBattle.conditions.item != ITEM_NONE)
        dest = RngText_AddString(dest, GetItemName(sBattle.conditions.item));
    else
        dest = RngText_AddString(dest, (sBattle.conditions.tool == RNG_BATTLE_PICKUP) ? sText_Pickup : sText_Pokerus);

    switch (sBattle.state)
    {
    case STATE_SEARCHING:
        return RngText_AddString(dest, sText_Searching);
    case STATE_ALWAYS:
        return RngText_AddString(dest, sText_Always);
    case STATE_IMPOSSIBLE:
        return RngText_AddString(dest, (sBattle.conditions.tool == RNG_BATTLE_PICKUP) ? sText_NoPickup : sText_NoPokerus);
    }

    dest = RngText_AddDecimal(dest, sBattle.target, RNG_FRAME_DIGITS);
    remaining = GetFramesToPress(advances) - RngTimer_GetLead();
    if (remaining > 0)
        dest = RngText_AddTime(dest, remaining + 59); // Rounded up
    else
        dest = RngText_AddString(dest, (remaining > -(s32)RngTimer_GetInterval()) ? sText_Now : sText_Passed);
    dest = RngText_AddString(dest, sText_Frames) - 1;
    return RngText_AddDecimal(dest, min(sBattle.window, 9), 1);
}

void RngBattle_UseBall(void)
{
    // Trainers block it without a random number
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        return;
    sHasUsedBall = TRUE;
    sIsQuickBall = FALSE;
    sBallAdvances = RngHud_GetPressAdvances();
}

void RngBattle_UseQuickBall(void)
{
    sHasUsedBall = TRUE;
    sIsQuickBall = TRUE;
    sBallAdvances = sFrameAdvances;
}

void RngBattle_BeginHit(u32 kind)
{
    LockRngFromVBlank();
    sPendingKind = kind;
    sPendingAdvances = RngHud_GetAdvances();
}

void RngBattle_EndHit(void)
{
    static const u8 sTools[] =
    {
        [RNG_BATTLE_KIND_BALL] = RNG_BATTLE_CATCH,
        [RNG_BATTLE_KIND_PICKUP] = RNG_BATTLE_PICKUP,
        [RNG_BATTLE_KIND_POKERUS] = RNG_BATTLE_POKERUS,
    };
    static const u8 sDelayTypes[] =
    {
        [RNG_BATTLE_KIND_BALL] = RNG_BATTLE_DELAY_BALL,
        [RNG_BATTLE_KIND_PICKUP] = RNG_BATTLE_DELAY_PICKUP,
        [RNG_BATTLE_KIND_POKERUS] = RNG_BATTLE_DELAY_POKERUS,
    };
    u32 delayType = sDelayTypes[sPendingKind];
    u32 press = sHasUsedBall ? sBallAdvances : RngHud_GetPressAdvances();
    u32 delay = sPendingAdvances - press;
    struct RngLogEntry entry;

    UnlockRngFromVBlank();
    sHasUsedBall = FALSE;
    if (sPendingKind == RNG_BATTLE_KIND_BALL)
    {
        if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
            delayType = RNG_BATTLE_DELAY_SAFARI_BALL;
        else if (sIsQuickBall)
            delayType = RNG_BATTLE_DELAY_QUICK_BALL;
        sIsQuickBall = FALSE;
    }

    if (RngBattle_GetTool() == sTools[sPendingKind] && sBattle.state == STATE_FOUND && sBattle.seed == gRngSeed)
    {
        memset(&entry, 0, sizeof(entry));
        entry.type = RNG_HIT_BALL + sPendingKind;
        entry.advances = sPendingAdvances;
        entry.offset = sPendingAdvances - sBattle.target;
        entry.hasTarget = TRUE;
        // Unless the player didn't care about the target
        if (abs((s32)(sPendingAdvances - sBattle.target)) <= PASSED_WAIT * 2)
            RngLog_Add(&entry);
        sBattle.state = STATE_NONE;
    }
    delay -= GetMessageDelay(delayType, gLastUsedItem);
    if (delay <= MAX_DELAY)
        RngId_GetKept()->battleDelays[delayType] = delay;
}
