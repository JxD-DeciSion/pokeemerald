#include "global.h"
#include "main.h"
#include "main_menu.h"
#include "palette.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Like the RNG menu, but for the Trainer ID of a new game

#define VALUE_COLUMN     12
#define ROW_FIRST_RESULT 2
#define ROWS_PER_RESULT  2
#define TIME_COLUMN 22 // After the advances of a TID

#define ID_DIGITS  5
#define PID_DIGITS 8

enum {
    ITEM_TID,
    ITEM_SID,
    ITEM_PID,
    ITEM_REACTION,
    ITEM_SEARCH,
    ITEM_FRAME,
    ITEM_COUNT
};

static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sResultCursor = 0;
static EWRAM_DATA u8 sTimeTimer = 0;
static EWRAM_DATA u8 sSearchTimer = 0;
static EWRAM_DATA bool8 sIsEntering = FALSE; // The ID of the current game, instead of a target
static EWRAM_DATA bool8 sIsEditing = FALSE;
static EWRAM_DATA u32 sFrame = 0;
static EWRAM_DATA u8 sDigit = 0;             // Counted from the left
static EWRAM_DATA bool8 sFilterMissing = FALSE;

static void Task_Filters(u8 taskId);
static void Task_EditDigits(u8 taskId);
static void Task_Results(u8 taskId);
static void Task_Exit(u8 taskId);

static const u8 sText_Any[] = _("ANY");
static const u8 sText_Adv[] = _("ADV");
static const u8 sText_Tid[] = _("TID");
static const u8 sText_Sid[] = _("SID");
static const u8 sText_At[] = _("AT");
static const u8 sText_Shiny[] = _("SHINY");
static const u8 sText_ChooseId[] = _("CHOOSE A TID SID OR SHINY PID FIRST");
static const u8 sText_TidInfo[] = _("TID: PRESS A ON OK FOR YOUR NAME");
static const u8 sText_SidInfo[] = _("SID: PRESS A ON THE LAST TEXT OF BIRCH");
static const u8 sText_EasyInfo[] = _("ONLY FOR NEW GAMES IN EASY MODE");
static const u8 sText_FilterHelp[] = _("A:CHANGE  SELECT:ANY  B:EXIT");
static const u8 sText_Unknown[] = _("UNKNOWN");
static const u8 sText_EnterInfo[] = _("USED TO FIND SHINY POKEMON");
static const u8 sText_EnterHelp[] = _("A:CHANGE  SELECT:UNKNOWN  B:BACK");
static const u8 sText_NoTarget[] = _("NONE");
static const u8 sText_FrameHelp[] = _("A:ENTER  LEFT/RIGHT:SHIFT  SELECT:NONE");
static const u8 sText_NoShift[] = _("   ");
static const u8 sText_Shift[] = _("SHIFT");
static const u8 sText_EditHelp[] = _("CONTROL PAD:CHANGE  A:OK");
static const u8 sText_ResultHelp[] = _("A:SET TARGET  B:BACK  R:MORE");

static const u8 sItemNames[ITEM_COUNT][13] =
{
    [ITEM_TID] = _("TID"),
    [ITEM_SID] = _("SID"),
    [ITEM_PID] = _("SHINY PID"),
    [ITEM_REACTION] = _("REACTION"),
    [ITEM_SEARCH] = _("SEARCH"),
    [ITEM_FRAME] = _("TID FRAME"),
};

static u32 GetItemCount(void)
{
    return sIsEntering ? ITEM_PID : ITEM_COUNT;
}

static u16 *GetItemId(u32 item)
{
    struct RngIdFilter *filter = RngId_GetFilter();
    struct RngTarget *target = &gSaveBlock1Ptr->rngTarget;

    if (item == ITEM_TID)
        return sIsEntering ? &target->enteredTid : &filter->tid;
    else
        return sIsEntering ? &target->enteredSid : &filter->sid;
}

static bool8 *GetItemFlag(u32 item)
{
    struct RngIdFilter *filter = RngId_GetFilter();

    if (sIsEntering)
        return (item == ITEM_TID) ? &gSaveBlock1Ptr->rngTarget.hasEnteredTid : &gSaveBlock1Ptr->rngTarget.hasEnteredSid;

    switch (item)
    {
    case ITEM_TID:
        return &filter->hasTid;
    case ITEM_SID:
        return &filter->hasSid;
    default:
        return &filter->hasPid;
    }
}

static void DrawStatusRow(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Adv);
    end = RngText_AddDecimal(end, RngHud_GetAdvances(), 10);
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, RNG_MENU_COLOR_DISABLED);
    RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
}

static u8 *AddItemValue(u8 *dest, u32 item)
{
    if (item == ITEM_REACTION)
        return RngTimer_AddMenuValue(dest);
    if (item == ITEM_FRAME)
    {
        if (!sIsEditing && !RngId_IsTargetSet())
            dest = RngText_AddString(RngText_AddString(dest, sText_NoTarget) - 1, sText_NoShift);
        else
            dest = RngText_AddDecimal(dest, sIsEditing ? sFrame : RngId_GetTargetFrame(), RNG_FRAME_DIGITS);
        if (sIsEditing)
            return dest;
        return RngTimer_AddShift(RngText_AddString(dest, sText_Shift));
    }
    if (!*GetItemFlag(item))
        return RngText_AddString(dest, sIsEntering ? sText_Unknown : sText_Any);

    switch (item)
    {
    case ITEM_TID:
    case ITEM_SID:
        return RngText_AddDecimal(dest, *GetItemId(item), ID_DIGITS);
    default:
        return RngText_AddHex(dest, RngId_GetFilter()->pid, PID_DIGITS);
    }
}

// Takes two rows, because the second one marks the digit that is being changed
static void DrawItem(u32 item)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 row = RNG_MENU_ROW_FIRST_ITEM + item * 2;
    u32 color = RNG_MENU_COLOR_TEXT;
    u32 i;

    text[0] = CHAR_SPACE;
    if (item == sCursor)
    {
        text[0] = CHAR_GREATER_THAN;
        color = RNG_MENU_COLOR_SELECTED;
    }

    end = RngText_AddString(&text[1], sItemNames[item]);
    if (item != ITEM_SEARCH)
    {
        while (end < &text[VALUE_COLUMN])
            *end++ = CHAR_SPACE;
        end = AddItemValue(end, item);
    }
    *end = EOS;
    RngMenu_DrawRow(row, text, color);

    end = text;
    if (item == sCursor && sIsEditing)
    {
        for (i = 0; i < VALUE_COLUMN + sDigit; i++)
            *end++ = CHAR_SPACE;
        *end++ = CHAR_HYPHEN;
    }
    *end = EOS;
    RngMenu_DrawRow(row + 1, text, color);
    RngMenu_CopyRows(row, 2);
}

static void DrawHelp(void)
{
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sIsEditing ? sText_EditHelp : sIsEntering ? sText_EnterHelp : sText_FilterHelp, RNG_MENU_COLOR_DISABLED);
    RngMenu_CopyRows(RNG_MENU_ROW_HELP, 1);
}

static void DrawInfo(void)
{
    static const u8 *const sNewGameInfo[] = {sText_EasyInfo, sText_TidInfo, sText_SidInfo};
    static const u8 sText_Empty[] = _("");
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sNewGameInfo); i++)
        RngMenu_DrawRow(RNG_MENU_ROW_INFO - 2 + i, sText_Empty, RNG_MENU_COLOR_TEXT);

    if (sIsEntering)
    {
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_EnterInfo, RNG_MENU_COLOR_TEXT);
    }
    else if (sFilterMissing)
    {
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_ChooseId, RNG_MENU_COLOR_SELECTED);
    }
    else if (sCursor == ITEM_FRAME)
    {
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_FrameHelp, RNG_MENU_COLOR_TEXT);
    }
    else if (sCursor == ITEM_REACTION)
    {
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, RngTimer_GetMenuHelp(), RNG_MENU_COLOR_TEXT);
    }
    else
    {
        for (i = 0; i < ARRAY_COUNT(sNewGameInfo); i++)
            RngMenu_DrawRow(RNG_MENU_ROW_INFO - 2 + i, sNewGameInfo[i], RNG_MENU_COLOR_TEXT);
    }
    RngMenu_CopyRows(RNG_MENU_ROW_INFO - 2, ARRAY_COUNT(sNewGameInfo));
}

static void DrawFilters(void)
{
    u32 i;

    RngMenu_ClearPage();
    DrawStatusRow();
    for (i = 0; i < GetItemCount(); i++)
        DrawItem(i);
    DrawInfo();
    DrawHelp();
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void DrawResultPage(void)
{
    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_ResultHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void DrawResultTime(u32 index)
{
    RngMenu_DrawTime(ROW_FIRST_RESULT + index * ROWS_PER_RESULT, TIME_COLUMN, RngId_GetResult(index)->tidAdvances,
                     RngHud_GetAdvances(), (index == sResultCursor) ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT);
}

// Like in the RNG menu. The time for the SID starts with the TID, so it stays the same.
static void UpdateTimes(void)
{
    u32 index = sTimeTimer++ % RNG_ID_MAX_RESULTS;

    if (index < RngId_GetResultCount())
    {
        DrawResultTime(index);
        RngMenu_CopyRows(ROW_FIRST_RESULT + index * ROWS_PER_RESULT, 1);
    }
    RngMenu_DrawAdvances(RngHud_GetAdvances());
    RngMenu_CopyRows(RNG_MENU_ROW_INFO, 1);
}

static void DrawResult(u32 index)
{
    const struct RngIdResult *result = RngId_GetResult(index);
    u32 row = ROW_FIRST_RESULT + index * ROWS_PER_RESULT;
    u32 color = (index == sResultCursor) ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT;
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;

    *end++ = (index == sResultCursor) ? CHAR_GREATER_THAN : CHAR_SPACE;
    end = RngText_AddString(end, sText_Tid);
    end = RngText_AddDecimal(end, result->tid, ID_DIGITS);
    end = RngText_AddString(end, sText_At);
    end = RngText_AddDecimal(end, result->tidAdvances, 7);
    *end = EOS;
    RngMenu_DrawRow(row, text, color);
    DrawResultTime(index);

    end = text;
    if (RngId_NeedsSid())
    {
        *end++ = CHAR_SPACE;
        end = RngText_AddString(end, sText_Sid);
        end = RngText_AddDecimal(end, result->sid, ID_DIGITS);
        end = RngText_AddString(end, sText_At);
        end = RngText_AddDecimal(end, result->sidAdvances, 7);
        end = RngText_AddTime(end, result->sidAdvances);
        if (RngId_IsWantedPidShiny(result->tid | (result->sid << 16)))
            end = RngText_AddString(end, sText_Shiny);
    }
    *end = EOS;
    RngMenu_DrawRow(row + 1, text, color);
    RngMenu_CopyRows(row, ROWS_PER_RESULT);
}

void CB2_InitRngIdMenu(void)
{
    sIsEntering = FALSE;
    sIsEditing = FALSE;
    sFilterMissing = FALSE;
    RngMenu_InitScreen(DrawFilters, Task_Filters);
}

void RngIdMenu_StartEntering(u8 taskId)
{
    sIsEntering = TRUE;
    sIsEditing = FALSE;
    sCursor = ITEM_TID;
    DrawFilters();
    gTasks[taskId].func = Task_Filters;
}

static void MoveCursor(s32 change)
{
    u32 previous = sCursor;

    sCursor = RngMenu_Cycle(sCursor, GetItemCount(), change);
    PlaySE(SE_SELECT);
    DrawItem(previous);
    DrawItem(sCursor);
    DrawInfo();
}

static void SetEditing(u8 taskId, bool32 isEditing)
{
    PlaySE(SE_SELECT);
    sIsEditing = isEditing;
    sDigit = 0;
    sFilterMissing = FALSE;
    DrawFilters();
    gTasks[taskId].func = isEditing ? Task_EditDigits : Task_Filters;
}

static void StartExit(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_Exit;
}

static void ReturnToFilters(u8 taskId)
{
    DrawFilters();
    gTasks[taskId].func = Task_Filters;
}

static void Task_Filters(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sIsEntering)
            RngMenu_ReturnToFilters(taskId);
        else
            StartExit(taskId);
    }
    else if (sCursor == ITEM_REACTION && !JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        if (RngTimer_HandleMenuInput(taskId, ReturnToFilters))
            DrawItem(ITEM_REACTION);
        else if (gTasks[taskId].func == Task_Filters)
            DrawStatusRow();
    }
    else if (JOY_NEW(A_BUTTON) && sCursor == ITEM_FRAME)
    {
        sFrame = RngId_IsTargetSet() ? RngId_GetTargetFrame() : RngHud_GetAdvances();
        SetEditing(taskId, TRUE);
    }
    else if (JOY_NEW(SELECT_BUTTON) && sCursor == ITEM_FRAME)
    {
        PlaySE(SE_SELECT);
        RngId_ClearTarget();
        DrawItem(ITEM_FRAME);
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT) && sCursor == ITEM_FRAME)
    {
        PlaySE(SE_SELECT);
        RngTimer_ChangeShift((gMain.newAndRepeatedKeys & DPAD_RIGHT) ? 1 : -1);
        DrawItem(ITEM_FRAME);
    }
    else if (JOY_NEW(A_BUTTON) && sCursor < ITEM_REACTION)
    {
        *GetItemFlag(sCursor) = TRUE;
        SetEditing(taskId, TRUE);
    }
    else if (JOY_NEW(A_BUTTON) && RngId_IsFilterEmpty())
    {
        PlaySE(SE_FAILURE);
        sFilterMissing = TRUE;
        DrawFilters();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngId_StartSearch();
        sResultCursor = 0;
        sSearchTimer = 0;
        DrawResultPage();
        gTasks[taskId].func = Task_Results;
    }
    else if (JOY_NEW(SELECT_BUTTON) && sCursor < ITEM_REACTION)
    {
        PlaySE(SE_SELECT);
        *GetItemFlag(sCursor) = FALSE;
        DrawItem(sCursor);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        MoveCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        MoveCursor(1);
    }
    else
    {
        DrawStatusRow();
    }
}

static void Task_EditDigits(u8 taskId)
{
    struct RngIdFilter *filter = RngId_GetFilter();
    u32 digitCount = (sCursor == ITEM_PID) ? PID_DIGITS : (sCursor == ITEM_FRAME) ? RNG_FRAME_DIGITS : ID_DIGITS;

    if (JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON))
    {
        if (sCursor == ITEM_FRAME && !JOY_NEW(B_BUTTON))
            RngId_SetTargetFrame(sFrame);
        SetEditing(taskId, FALSE);
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sDigit = RngMenu_Cycle(sDigit, digitCount, (gMain.newAndRepeatedKeys & DPAD_LEFT) ? -1 : 1);
        DrawItem(sCursor);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        s32 change = (gMain.newAndRepeatedKeys & DPAD_UP) ? 1 : -1;
        u16 *id;

        PlaySE(SE_SELECT);
        switch (sCursor)
        {
        case ITEM_TID:
        case ITEM_SID:
            id = GetItemId(sCursor);
            *id = RngMenu_ChangeDigit(*id, 10, sDigit, ID_DIGITS, 0xFFFF, change);
            break;
        case ITEM_FRAME:
            sFrame = RngMenu_ChangeDigit(sFrame, 10, sDigit, RNG_FRAME_DIGITS, RNG_FRAME_MAX, change);
            break;
        case ITEM_PID:
            filter->pid = RngMenu_ChangeDigit(filter->pid, 16, sDigit, PID_DIGITS, 0xFFFFFFFF, change);
            break;
        }
        DrawItem(sCursor);
    }
}

static void Task_Results(u8 taskId)
{
    u32 count = RngId_GetResultCount();
    u32 i;
    bool32 searching;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawFilters();
        gTasks[taskId].func = Task_Filters;
        return;
    }
    if (JOY_NEW(A_BUTTON) && count != 0)
    {
        PlaySE(SE_SUCCESS);
        RngId_SetTarget(RngId_GetResult(sResultCursor));
        StartExit(taskId);
        return;
    }
    if (JOY_NEW(R_BUTTON) && count == RNG_ID_MAX_RESULTS)
    {
        PlaySE(SE_SELECT);
        RngId_ClearResults();
        sResultCursor = 0;
        DrawResultPage();
        return;
    }
    if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && count > 1)
    {
        u32 previous = sResultCursor;

        PlaySE(SE_SELECT);
        sResultCursor = RngMenu_Cycle(sResultCursor, count, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawResult(previous);
        DrawResult(sResultCursor);
        return;
    }

    UpdateTimes();
    if (count == RNG_ID_MAX_RESULTS)
        return;

    searching = RngId_RunSearch();
    for (i = count; i < RngId_GetResultCount(); i++)
        DrawResult(i);
    if (sSearchTimer++ % 8 == 0 || !searching)
    {
        RngMenu_DrawProgress(searching, RngId_GetProgress(), 0);
        RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
    }
    if (!searching && RngId_GetResultCount() == 0)
        RngMenu_DrawNothingFound();
}

static void Task_Exit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(CB2_ReinitMainMenu);
    }
}
