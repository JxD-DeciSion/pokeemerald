#include "global.h"
#include "main.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_tools.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/songs.h"

// Only for normal mode. The player measures the time that decided the SID when starting the game, and gets a list
// of the SIDs around it. Which one is right has to be found out by looking for shiny Pokémon with them.

#define ROWS_PER_ITEM   2
#define VALUE_COLUMN    12
#define ROW_FIRST_INFO  12
#define ROW_NAMES       1
#define ROW_FIRST_SID   2
#define SIDS_PER_PAGE   15
#define PAGE_COUNT      50
#define STATE_COLUMN    29

#define SID_DIGITS      5
#define TIME_DIGITS     6

// SIDs that only differ in the lowest three bits make the same Pokémon shiny, so ruling out one rules out all of them
#define IS_SAME_FOR_SHINIES(a, b) (((a) ^ (b)) < SHINY_ODDS)

enum {
    ITEM_TIME,
    ITEM_FRAME,
    ITEM_LIST,
    ITEM_SID,
    ITEM_COUNT
};

static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sListCursor = 0;
static EWRAM_DATA u8 sPage = 0;
static EWRAM_DATA bool8 sIsEditing = FALSE;
static EWRAM_DATA u8 sDigit = 0; // Counted from the left
static EWRAM_DATA u32 sFrame = 0;
static EWRAM_DATA bool8 sIsMessageShown = FALSE;

static void Task_Items(u8 taskId);
static void Task_EditDigits(u8 taskId);
static void Task_List(u8 taskId);

static const u8 sText_Unknown[] = _("UNKNOWN");
static const u8 sText_Confirmed[] = _("CONFIRMED BY A SHINY");
static const u8 sText_NotSet[] = _("NOT SET");
static const u8 sText_ItemHelp[] = _("A:CHOOSE  SELECT:DELETE  B:BACK");
static const u8 sText_EditHelp[] = _("CONTROL PAD:CHANGE  A:OK");
static const u8 sText_Names[] = _(" OFF  ADV     SID   TIME");
static const u8 sText_InUse[] = _("IN USE");
static const u8 sText_RuledOut[] = _("RULED OUT");
static const u8 sText_ListInfo[] = _("RULE OUT A SID IF NO SHINY COMES OF IT");
static const u8 sText_ListHelp[] = _("A:USE  SELECT:RULE OUT  L/R:PAGE  B:BACK");
static const u8 sText_Full[] = _("NO ROOM TO RULE OUT MORE");
static const u8 sText_NoTime[] = _("ENTER A TIME OR ADV FIRST");

static const u8 sItemNames[ITEM_COUNT][11] =
{
    [ITEM_TIME] = _("TIME"),
    [ITEM_FRAME] = _("ADV"),
    [ITEM_LIST] = _("CANDIDATES"),
    [ITEM_SID] = _("SID"),
};

static const u8 sInfo[][RNG_TEXT_COLUMNS + 1] =
{
    _("TIME: FROM PRESSING A ON OK FOR YOUR"),
    _("NAME UNTIL PRESSING A ON THE LAST TEXT"),
    _("OF BIRCH. ADV: WHAT WAS SHOWN THEN."),
    _("ENTER ONE OF BOTH."),
};

// Of the time, with a character after each two digits
static const u8 sTimeColumns[TIME_DIGITS] = {0, 1, 3, 4, 6, 7};
static const u16 sTimePlaces[TIME_DIGITS] = {60000, 6000, 1000, 100, 10, 1};

static struct RngTarget *GetTarget(void)
{
    return &gSaveBlock1Ptr->rngTarget;
}

static u8 *AddTime(u8 *dest, u32 time)
{
    dest = RngText_AddDecimal(dest, time / 6000, 2);
    dest[-1] = CHAR_COLON;
    dest = RngText_AddDecimal(dest, time / 100 % 60, 2);
    dest[-1] = CHAR_PERIOD;
    return RngText_AddDecimal(dest, time % 100, 2);
}

static u8 *AddItemValue(u8 *dest, u32 item)
{
    u32 time = GetTarget()->sidSearch.time;

    switch (item)
    {
    case ITEM_TIME:
        if (time == 0 && !(sIsEditing && sCursor == item))
            return RngText_AddString(dest, sText_NotSet);
        return AddTime(dest, time);
    case ITEM_FRAME:
        if (sIsEditing && sCursor == item)
            return RngText_AddDecimal(dest, sFrame, RNG_FRAME_DIGITS);
        if (time == 0)
            return RngText_AddString(dest, sText_NotSet);
        return RngText_AddDecimal(dest, RngId_TimeToAdvances(time), RNG_FRAME_DIGITS);
    case ITEM_SID:
        if (!GetTarget()->hasEnteredSid)
            return RngText_AddString(dest, sText_Unknown);
        dest = RngText_AddDecimal(dest, GetTarget()->enteredSid, SID_DIGITS);
        if (RngId_IsSidConfirmed())
            dest = RngText_AddString(dest, sText_Confirmed);
        return dest;
    default:
        return dest;
    }
}

static void DrawItem(u32 item)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 digit[2];
    u8 *end;
    u32 row = RNG_MENU_ROW_FIRST_ITEM + item * ROWS_PER_ITEM;
    u32 color = RNG_MENU_COLOR_TEXT;

    text[0] = CHAR_SPACE;
    if (item == sCursor)
    {
        text[0] = CHAR_GREATER_THAN;
        color = RNG_MENU_COLOR_SELECTED;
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
        u32 column = VALUE_COLUMN + ((item == ITEM_TIME) ? sTimeColumns[sDigit] : sDigit);

        digit[0] = text[column];
        digit[1] = EOS;
        RngMenu_DrawTextAt(row, column, digit, RNG_MENU_COLOR_BG, RNG_MENU_COLOR_SELECTED);
    }
}

static void DrawItems(void)
{
    u32 i;

    RngMenu_ClearPage();
    for (i = 0; i < ITEM_COUNT; i++)
        DrawItem(i);
    for (i = 0; i < ARRAY_COUNT(sInfo); i++)
        RngMenu_DrawRow(ROW_FIRST_INFO + i, sInfo[i], RNG_MENU_COLOR_TEXT);
    if (sIsMessageShown)
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_NoTime, RNG_MENU_COLOR_SELECTED);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sIsEditing ? sText_EditHelp : sText_ItemHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

static s32 FindRuledOut(u32 sid)
{
    const struct RngSidSearch *search = &GetTarget()->sidSearch;
    s32 i;

    for (i = 0; i < search->ruledOutCount; i++)
    {
        if (IS_SAME_FOR_SHINIES(search->ruledOut[i], sid))
            return i;
    }
    return -1;
}

// The closest to the measured time come first: 0, -1, +1, -2, ...
static s32 GetListOffset(u32 index)
{
    s32 offset = (index + 1) / 2;

    return (index & 1) ? -offset : offset;
}

// Returns FALSE if that would be before the TID
static bool32 GetListSid(u32 position, u16 *sid)
{
    s32 advances = RngId_GetCandidateAdvances() + GetListOffset(sPage * SIDS_PER_PAGE + position);

    if (advances < 0)
        return FALSE;
    *sid = RngId_GetSidAt(advances);
    return TRUE;
}

static void DrawSid(u32 position)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;
    u32 row = ROW_FIRST_SID + position;
    u32 color = RNG_MENU_COLOR_TEXT;
    s32 offset = GetListOffset(sPage * SIDS_PER_PAGE + position);
    s32 frame = RngId_TimeToAdvances(GetTarget()->sidSearch.time) + offset;
    u16 sid;

    *end++ = (position == sListCursor) ? CHAR_GREATER_THAN : CHAR_SPACE;
    *end++ = (offset < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    end = RngText_AddDecimal(end, abs(offset), 3);
    if (frame >= 0 && GetListSid(position, &sid))
    {
        end = RngText_AddDecimal(end, frame, RNG_FRAME_DIGITS);
        end = RngText_AddDecimal(end, sid, SID_DIGITS);
        end = AddTime(end, RngId_AdvancesToTime(frame));
        while (end < &text[STATE_COLUMN])
            *end++ = CHAR_SPACE;
        if (FindRuledOut(sid) >= 0)
        {
            end = RngText_AddString(end, sText_RuledOut);
            color = RNG_MENU_COLOR_DISABLED;
        }
        else if (GetTarget()->hasEnteredSid && GetTarget()->enteredSid == sid)
        {
            end = RngText_AddString(end, sText_InUse);
            color = RNG_MENU_COLOR_NATURE_ATK;
        }
    }
    *end = EOS;
    RngMenu_DrawRow(row, text, (position == sListCursor) ? RNG_MENU_COLOR_SELECTED : color);
}

static void DrawList(void)
{
    u32 i;

    RngMenu_ClearPage();
    RngMenu_DrawRow(ROW_NAMES, sText_Names, RNG_MENU_COLOR_DISABLED);
    for (i = 0; i < SIDS_PER_PAGE; i++)
        DrawSid(i);
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, sIsMessageShown ? sText_Full : sText_ListInfo, sIsMessageShown ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_ListHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void ReturnToItems(u8 taskId)
{
    PlaySE(SE_SELECT);
    sIsEditing = FALSE;
    sIsMessageShown = FALSE;
    DrawItems();
    gTasks[taskId].func = Task_Items;
}

void RngSidMenu_Open(u8 taskId)
{
    sIsEditing = FALSE;
    sIsMessageShown = FALSE;
    DrawItems();
    gTasks[taskId].func = Task_Items;
}

static void ChooseItem(u8 taskId)
{
    if (sCursor == ITEM_LIST)
    {
        if (GetTarget()->sidSearch.time == 0)
        {
            PlaySE(SE_FAILURE);
            sIsMessageShown = TRUE;
            DrawItems();
            return;
        }
        PlaySE(SE_SELECT);
        sIsMessageShown = FALSE;
        DrawList();
        gTasks[taskId].func = Task_List;
        return;
    }

    PlaySE(SE_SELECT);
    if (sCursor == ITEM_FRAME)
        sFrame = RngId_TimeToAdvances(GetTarget()->sidSearch.time);
    sIsEditing = TRUE;
    sIsMessageShown = FALSE;
    sDigit = 0;
    DrawItems();
    gTasks[taskId].func = Task_EditDigits;
}

static void DeleteItem(void)
{
    if (sCursor == ITEM_LIST)
        return;

    PlaySE(SE_SELECT);
    if (sCursor == ITEM_SID)
        GetTarget()->hasEnteredSid = FALSE;
    else
        GetTarget()->sidSearch.time = 0;
    RngId_StoreSid();
    DrawItems();
}

static void Task_Items(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngTools_OpenPage(taskId);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        ChooseItem(taskId);
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        DeleteItem();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, ITEM_COUNT, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawItems();
    }
}

static void SetTime(u32 time)
{
    if (GetTarget()->sidSearch.time != time)
    {
        GetTarget()->sidSearch.time = time;
        sPage = 0;
        sListCursor = 0;
    }
}

static void ChangeDigit(s32 change)
{
    struct RngTarget *target = GetTarget();
    u32 place, base, current;

    switch (sCursor)
    {
    case ITEM_TIME:
        place = sTimePlaces[sDigit];
        base = (sDigit == 2) ? 6 : 10; // The seconds only go up to 59
        current = target->sidSearch.time / place % base;
        SetTime(target->sidSearch.time + (RngMenu_Cycle(current, base, change) - current) * place);
        break;
    case ITEM_FRAME:
        sFrame = RngMenu_ChangeDigit(sFrame, 10, sDigit, RNG_FRAME_DIGITS, RNG_FRAME_MAX, change);
        break;
    case ITEM_SID:
        target->enteredSid = RngMenu_ChangeDigit(target->enteredSid, 10, sDigit, SID_DIGITS, 0xFFFF, change);
        break;
    }
}

static void Task_EditDigits(u8 taskId)
{
    static const u8 sDigitCounts[ITEM_COUNT] =
    {
        [ITEM_TIME] = TIME_DIGITS,
        [ITEM_FRAME] = RNG_FRAME_DIGITS,
        [ITEM_SID] = SID_DIGITS,
    };

    if (JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON))
    {
        if (sCursor == ITEM_FRAME && sFrame != RngId_TimeToAdvances(GetTarget()->sidSearch.time))
            SetTime(RngId_AdvancesToTime(sFrame));
        if (sCursor == ITEM_SID)
            GetTarget()->hasEnteredSid = TRUE;
        RngId_StoreSid();
        ReturnToItems(taskId);
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sDigit = RngMenu_Cycle(sDigit, sDigitCounts[sCursor], (gMain.newAndRepeatedKeys & DPAD_LEFT) ? -1 : 1);
        DrawItems();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        ChangeDigit((gMain.newAndRepeatedKeys & DPAD_UP) ? 1 : -1);
        DrawItems();
    }
}

static void UseSid(u32 sid)
{
    GetTarget()->enteredSid = sid;
    GetTarget()->hasEnteredSid = TRUE;
    RngId_StoreSid();
    PlaySE(SE_SUCCESS);
}

static void ToggleRuledOut(u32 sid)
{
    struct RngTarget *target = GetTarget();
    struct RngSidSearch *search = &target->sidSearch;
    s32 index = FindRuledOut(sid);

    if (index >= 0)
    {
        search->ruledOut[index] = search->ruledOut[--search->ruledOutCount];
    }
    else if (search->ruledOutCount == RNG_SID_RULED_OUT_MAX)
    {
        PlaySE(SE_FAILURE);
        sIsMessageShown = TRUE;
        return;
    }
    else
    {
        search->ruledOut[search->ruledOutCount++] = sid;
        if (IS_SAME_FOR_SHINIES(target->enteredSid, sid))
            target->hasEnteredSid = FALSE;
    }
    RngId_StoreSid();
    PlaySE(SE_SELECT);
}

static void Task_List(u8 taskId)
{
    u16 sid;

    if (JOY_NEW(B_BUTTON))
    {
        ReturnToItems(taskId);
    }
    else if (JOY_NEW(A_BUTTON | SELECT_BUTTON))
    {
        sIsMessageShown = FALSE;
        if (!GetListSid(sListCursor, &sid) || (JOY_NEW(A_BUTTON) && FindRuledOut(sid) >= 0))
            PlaySE(SE_FAILURE);
        else if (JOY_NEW(A_BUTTON))
            UseSid(sid);
        else
            ToggleRuledOut(sid);
        DrawList();
    }
    else if (JOY_NEW(L_BUTTON | R_BUTTON))
    {
        PlaySE(SE_SELECT);
        sPage = RngMenu_Cycle(sPage, PAGE_COUNT, JOY_NEW(L_BUTTON) ? -1 : 1);
        sListCursor = 0;
        DrawList();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sListCursor = RngMenu_Cycle(sListCursor, SIDS_PER_PAGE, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawList();
    }
}
