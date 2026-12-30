#include "global.h"
#include "item.h"
#include "main.h"
#include "pokemon_storage_system.h"
#include "rng_battle.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_menu.h"
#include "rng_seeds.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "rng_tools.h"
#include "sound.h"
#include "task.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/songs.h"

#define VALUE_COLUMN 14

// When going to the target, this many advances are left to get to the Pokémon
#define SKIP_REST 1200

enum {
    ITEM_DISPLAY,
    ITEM_REACTION,
    ITEM_LIST,
    ITEM_LOG,
    ITEM_FEEBAS,
    ITEM_BATTLE,
    ITEM_PICKUP,
    ITEM_SKIP,
    ITEM_OFFSET,
    ITEM_SEED,
    ITEM_COUNT
};

static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA bool8 sIsEditing = FALSE; // The frame of the current item
static EWRAM_DATA u8 sDigit = 0;
static EWRAM_DATA u32 sFrame = 0;

static void Task_Tools(u8 taskId);
static void Task_EditFrame(u8 taskId);

static const u8 sText_Title[] = _("MORE");
static const u8 sText_Adv[] = _("ADV");
static const u8 sText_Shown[] = _("SHOWN");
static const u8 sText_Hidden[] = _("HIDDEN");
static const u8 sText_Show[] = _("A:SHOW");
static const u8 sText_NotHere[] = _("ONLY ON ROUTE 119");
static const u8 sText_AnyItem[] = _("ANY ITEM");
static const u8 sText_Choose[] = _("A:CHOOSE A FRAME");
static const u8 sText_NoOffset[] = _("NONE");
static const u8 sText_Plus[] = _("+");
static const u8 sText_SeedClock[] = _("FROM THE CLOCK");
static const u8 sText_Help[] = _("B:BACK TO THE SEARCH");
static const u8 sText_EditHelp[] = _("CONTROL PAD:CHANGE  A:SKIP  B:CANCEL");
static const u8 sText_OffsetEditHelp[] = _("A:OK  B:CANCEL  SELECT:BEFORE THE TARGET");

static const u8 sItemNames[ITEM_COUNT][13] =
{
    [ITEM_DISPLAY] = _("DISPLAY"),
    [ITEM_REACTION] = _("REACTION"),
    [ITEM_LIST] = _("TARGET LIST"),
    [ITEM_LOG] = _("LAST HITS"),
    [ITEM_FEEBAS] = _("FEEBAS TILES"),
    [ITEM_BATTLE] = _("IN BATTLE"),
    [ITEM_PICKUP] = _("PICKUP"),
    [ITEM_SKIP] = _("SKIP TO"),
    [ITEM_OFFSET] = _("ADV OFFSET"),
    [ITEM_SEED] = _("START SEED"),
};

static const u8 sBattleToolNames[RNG_BATTLE_COUNT][25] =
{
    [RNG_BATTLE_OFF] = _("NO COUNTDOWN"),
    [RNG_BATTLE_CATCH] = _("COUNTDOWN TO CATCH IT"),
    [RNG_BATTLE_PICKUP] = _("COUNTDOWN TO PICKUP"),
    [RNG_BATTLE_POKERUS] = _("COUNTDOWN TO POKERUS"),
};

static const u8 sBattleToolHelp[RNG_BATTLE_COUNT][40] =
{
    [RNG_BATTLE_OFF] = _(""),
    [RNG_BATTLE_CATCH] = _("FOR THE A ON USE AFTER CHOOSING A BALL"),
    [RNG_BATTLE_PICKUP] = _("FOR THE LAST A AFTER WINNING"),
    [RNG_BATTLE_POKERUS] = _("FOR THE LAST A OF THE BATTLE"),
};

static const u8 sText_ListHelp[] = _("AIM FOR ONE AFTER THE OTHER");
static const u8 sText_LogHelp[] = _("HOW FAR OFF YOU WERE");
static const u8 sText_SkipHelp[] = _("FAST-FORWARDS THE RNG");
static const u8 sText_OffsetHelp[] = _("START THERE AFTER EVERY RESET SELECT:OFF");
static const u8 sText_SeedHelp[] = _("SAVE IT FOR THE NEXT TIME YOU CONTINUE");

static bool32 IsItemEnabled(u32 item)
{
    switch (item)
    {
    case ITEM_FEEBAS:
        return IsOnRoute119();
    case ITEM_PICKUP:
        return RngBattle_GetTool() == RNG_BATTLE_PICKUP;
    default:
        return TRUE;
    }
}

static u8 *AddCountAndShow(u8 *dest, u32 count)
{
    dest = RngText_AddDecimal(dest, count, 1);
    return RngText_AddString(dest, sText_Show);
}

static u8 *AddItemValue(u8 *dest, u32 item)
{
    u16 pickupItem;

    switch (item)
    {
    case ITEM_DISPLAY:
        return RngText_AddString(dest, gPokemonStoragePtr->rngTarget.hideDisplay ? sText_Hidden : sText_Shown);
    case ITEM_REACTION:
        return RngTimer_AddMenuValue(dest);
    case ITEM_LIST:
        return AddCountAndShow(dest, RngList_GetCount());
    case ITEM_LOG:
        return AddCountAndShow(dest, RngLog_GetCount());
    case ITEM_FEEBAS:
        return RngText_AddString(dest, IsItemEnabled(item) ? sText_Show : sText_NotHere);
    case ITEM_BATTLE:
        return RngText_AddString(dest, sBattleToolNames[RngBattle_GetTool()]);
    case ITEM_PICKUP:
        pickupItem = RngBattle_GetPickupItem();
        return RngText_AddString(dest, (pickupItem == ITEM_NONE) ? sText_AnyItem : GetItemName(pickupItem));
    case ITEM_SKIP:
        if (sIsEditing && sCursor == item)
            return RngText_AddDecimal(dest, sFrame, RNG_ADVANCE_DIGITS);
        return RngText_AddString(dest, sText_Choose);
    case ITEM_OFFSET:
        if (sIsEditing && sCursor == item)
            return RngText_AddDecimal(dest, sFrame, RNG_ADVANCE_DIGITS);
        if (RngHud_GetOffset() == 0)
            return RngText_AddString(dest, sText_NoOffset);
        return RngText_AddAdvances(RngText_AddString(dest, sText_Plus) - 1, RngHud_GetOffset());
    default:
        if (RngId_IsClockMode())
            return RngText_AddString(dest, sText_SeedClock);
        dest = RngText_AddHex(dest, RngId_GetStartSeed(), 4);
        if (RngId_GetStartSeed() != 0 && RngSeeds_Find(RngId_GetStartSeed()) != RNG_SEEDS_COUNT)
            dest = RngSeeds_AddIvs(dest, RngSeeds_Find(RngId_GetStartSeed()));
        return dest;
    }
}

static void DrawItem(u32 item)
{
    u32 row = RNG_MENU_ROW_FIRST_ITEM + 1 + item;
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
    RngMenu_DrawRow(row, text, color);

    if (item == sCursor && sIsEditing)
    {
        // Mark the digit that is being changed
        u8 digit[2] = {text[VALUE_COLUMN + sDigit], EOS};

        RngMenu_DrawTextAt(row, VALUE_COLUMN + sDigit, digit, RNG_MENU_COLOR_BG, RNG_MENU_COLOR_SELECTED);
    }
}

static void DrawStatus(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Adv);
    end = RngText_AddDecimal(end, RngHud_GetAdvances(), 10);
    end = RngText_AddString(end, sText_Title);
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, RNG_MENU_COLOR_DISABLED);
    RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
}

static const u8 *GetInfo(void)
{
    static const u8 sText_Nothing[] = _("");

    if (sIsEditing)
        return (sCursor == ITEM_OFFSET) ? sText_OffsetEditHelp : sText_EditHelp;

    switch (sCursor)
    {
    case ITEM_REACTION:
        return RngTimer_GetMenuHelp();
    case ITEM_LIST:
        return sText_ListHelp;
    case ITEM_LOG:
        return sText_LogHelp;
    case ITEM_BATTLE:
    case ITEM_PICKUP:
        return sBattleToolHelp[RngBattle_GetTool()];
    case ITEM_SKIP:
        return sText_SkipHelp;
    case ITEM_OFFSET:
        return sText_OffsetHelp;
    case ITEM_SEED:
        return sText_SeedHelp;
    default:
        return sText_Nothing;
    }
}

static void DrawPage(void)
{
    u32 i;

    RngMenu_ClearPage();
    DrawStatus();
    for (i = 0; i < ITEM_COUNT; i++)
        DrawItem(i);
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, GetInfo(), RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_Help, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngTools_OpenPage(u8 taskId)
{
    DrawPage();
    gTasks[taskId].func = Task_Tools;
}

// Most of the time the target is what the player is waiting for.
// Returns 0 if there is none, or not enough time before it
static u32 GetFrameBeforeTarget(void)
{
    const struct RngTarget *target = &gPokemonStoragePtr->rngTarget;
    u32 rest = RngHud_GetDelay(target->type) + SKIP_REST;

    return (target->active && target->advances > rest) ? target->advances - rest : 0;
}

static void StartEditing(u8 taskId)
{
    u32 now = RngHud_GetAdvances();

    if (sCursor == ITEM_OFFSET && RngHud_GetOffset() != 0)
        sFrame = RngHud_GetOffset();
    else
        sFrame = GetFrameBeforeTarget();
    if (sCursor == ITEM_SKIP && sFrame <= now)
        sFrame = now + SKIP_REST;
    sDigit = RNG_ADVANCE_FIRST_DIGIT;
    sIsEditing = TRUE;
    DrawPage();
    gTasks[taskId].func = Task_EditFrame;
}

static void Task_EditFrame(u8 taskId)
{
    if (sCursor == ITEM_SKIP && JOY_NEW(A_BUTTON) && sFrame <= RngHud_GetAdvances())
    {
        // There is no way back but a reset
        PlaySE(SE_FAILURE);
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(JOY_NEW(A_BUTTON) ? SE_SUCCESS : SE_SELECT);
        if (JOY_NEW(A_BUTTON) && sCursor == ITEM_OFFSET)
            RngHud_SetOffset(sFrame);
        else if (JOY_NEW(A_BUTTON))
            RngHud_SkipTo(sFrame);
        sIsEditing = FALSE;
        RngTools_OpenPage(taskId);
    }
    else if (sCursor == ITEM_OFFSET && JOY_NEW(SELECT_BUTTON))
    {
        sFrame = GetFrameBeforeTarget();
        PlaySE((sFrame != 0) ? SE_SELECT : SE_FAILURE);
        DrawPage();
    }
    else if (JOY_REPEAT(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        if (gMain.newAndRepeatedKeys & DPAD_LEFT)
            sDigit = RngMenu_Cycle(sDigit, RNG_ADVANCE_DIGITS, -1);
        else if (gMain.newAndRepeatedKeys & DPAD_RIGHT)
            sDigit = RngMenu_Cycle(sDigit, RNG_ADVANCE_DIGITS, 1);
        else
            sFrame = RngMenu_ChangeDigit(sFrame, 10, sDigit, RNG_ADVANCE_DIGITS, RNG_ADVANCE_MAX, (gMain.newAndRepeatedKeys & DPAD_UP) ? 1 : -1);
        DrawItem(sCursor);
        RngMenu_CopyRows(RNG_MENU_ROW_FIRST_ITEM + 1 + sCursor, 1);
    }
    else
    {
        DrawStatus();
    }
}

// Seed 0, the clock, and then the special seeds
static void ChangeSeed(s32 change)
{
    u32 current = 0;

    if (RngId_IsClockMode())
        current = 1;
    else if (RngId_GetStartSeed() != 0)
        current = 2 + RngSeeds_Find(RngId_GetStartSeed()) % RNG_SEEDS_COUNT;

    current = RngMenu_Cycle(current, 2 + RNG_SEEDS_COUNT, change);
    if (current == 1)
        RngId_SetClockMode(TRUE);
    else
        RngId_SetStartSeed((current == 0) ? 0 : RngSeeds_GetSeed(current - 2));
}

// Returns FALSE if the item can't be changed like this
static bool32 ChangeItem(s32 change)
{
    switch (sCursor)
    {
    case ITEM_DISPLAY:
        gPokemonStoragePtr->rngTarget.hideDisplay ^= TRUE;
        return TRUE;
    case ITEM_BATTLE:
        RngBattle_ChangeTool(change);
        return TRUE;
    case ITEM_PICKUP:
        RngBattle_ChangePickupItem(change);
        return TRUE;
    case ITEM_SEED:
        ChangeSeed(change);
        return TRUE;
    default:
        return FALSE;
    }
}

static void OpenItem(u8 taskId)
{
    PlaySE(SE_SELECT);
    switch (sCursor)
    {
    case ITEM_LIST:
        RngList_OpenPage(taskId);
        break;
    case ITEM_LOG:
        RngLog_OpenPage(taskId);
        break;
    case ITEM_FEEBAS:
        RngFeebas_OpenPage(taskId);
        break;
    case ITEM_SKIP:
    case ITEM_OFFSET:
        StartEditing(taskId);
        break;
    default:
        ChangeItem(1);
        DrawPage();
        break;
    }
}

static void Task_Tools(u8 taskId)
{
    if (JOY_NEW(B_BUTTON) || (JOY_NEW(START_BUTTON) && sCursor != ITEM_REACTION))
    {
        PlaySE(SE_SELECT);
        RngMenu_ReturnToFilters(taskId);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, ITEM_COUNT, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawPage();
    }
    else if (sCursor == ITEM_REACTION)
    {
        if (RngTimer_HandleMenuInput(taskId, RngTools_OpenPage))
            DrawPage();
        else if (gTasks[taskId].func == Task_Tools)
            DrawStatus();
    }
    else if (sCursor == ITEM_OFFSET && JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngHud_SetOffset(0);
        DrawPage();
    }
    else if (JOY_NEW(A_BUTTON) && IsItemEnabled(sCursor))
    {
        OpenItem(taskId);
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT) && IsItemEnabled(sCursor))
    {
        if (ChangeItem((gMain.newAndRepeatedKeys & DPAD_LEFT) ? -1 : 1))
        {
            PlaySE(SE_SELECT);
            DrawPage();
        }
    }
    else
    {
        DrawStatus();
    }
}
