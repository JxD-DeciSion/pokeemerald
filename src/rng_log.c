#include "global.h"
#include "data.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "region_map.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_tools.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define ROW_FIRST       2
#define ROWS_PER_ENTRY  2

#define TIME_COLUMN     9
#define SPECIES_COLUMN  18
#define TYPE_COLUMN     15 // In the second row
#define MAP_COLUMN      25

// The next target has to be at least this many advances away, to have time for the countdown
#define NEXT_TARGET_WAIT 600

// How long a target that was missed or hit is still shown
#define OLD_TARGET_WAIT  300

// Longer than any name, because names are cut off when drawing the row
#define TEXT_SIZE 64

static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sTimeTimer = 0;

static void Task_ListPage(u8 taskId);
static void Task_LogPage(u8 taskId);

static const u8 sText_ListTitle[] = _("TARGET LIST");
static const u8 sText_ListEmpty[] = _("ADD SEARCH RESULTS WITH SELECT");
static const u8 sText_ListHelp[] = _("A:TARGET SELECT:DELETE START:AUTO B:BACK");
static const u8 sText_AutoOn[] = _("AUTO: THE NEXT ONE BECOMES THE TARGET");
static const u8 sText_AutoOff[] = _("AUTO IS OFF");
static const u8 sText_OtherSeed[] = _("SEED");
static const u8 sText_LogTitle[] = _("LAST HITS");
static const u8 sText_LogEmpty[] = _("NOTHING YET");
static const u8 sText_LogHelp[] = _("SELECT:CLEAR  B:BACK");
static const u8 sText_Exact[] = _("EXACT");
static const u8 sText_Of[] = _("OF");
static const u8 sText_Off[] = _("OFF");
static const u8 sText_NoTarget[] = _("NO TARGET");
static const u8 sText_NoTargetShort[] = _("-");
static const u8 sText_Shiny[] = _("SHINY");

static const u8 sTypeNames[RNG_HIT_COUNT][10] =
{
    [RNG_TYPE_STATIC] = _("GIFT/FIX"),
    [RNG_TYPE_GRASS] = _("GRASS"),
    [RNG_TYPE_SURF] = _("SURFING"),
    [RNG_TYPE_OLD_ROD] = _("OLD ROD"),
    [RNG_TYPE_GOOD_ROD] = _("GOOD ROD"),
    [RNG_TYPE_SUPER_ROD] = _("SUPER ROD"),
    [RNG_TYPE_ROCK_SMASH] = _("SMASH"),
    [RNG_TYPE_EGG] = _("EGG LAID"),
    [RNG_TYPE_EGG_IVS] = _("EGG"),
    [RNG_TYPE_STARTER] = _("STARTER"),
    [RNG_HIT_TID] = _("TID"),
    [RNG_HIT_SID] = _("SID"),
    [RNG_HIT_BALL] = _("BALL"),
    [RNG_HIT_PICKUP] = _("PICKUP"),
    [RNG_HIT_POKERUS] = _("POKERUS"),
};

void RngLog_Add(const struct RngLogEntry *entry)
{
    struct RngKept *kept = RngId_GetKept();
    u32 i;

    for (i = RNG_LOG_SIZE - 1; i > 0; i--)
        kept->log[i] = kept->log[i - 1];
    kept->log[0] = *entry;
    if (kept->logCount < RNG_LOG_SIZE)
        kept->logCount++;
}

u32 RngLog_GetCount(void)
{
    return RngId_GetKept()->logCount;
}

// The list is in the save file, but also survives a reset without saving
static struct RngTargetList *GetList(void)
{
    struct RngKept *kept = RngId_GetKept();
    u32 trainerId = T1_READ_32(gSaveBlock2Ptr->playerTrainerId);

    if (kept->listOwner != trainerId)
    {
        kept->listOwner = trainerId;
        kept->list = gPokemonStoragePtr->rngTarget.list;
        if (kept->list.count > RNG_TARGET_LIST_SIZE)
            kept->list.count = 0;
    }
    return &kept->list;
}

static void StoreList(void)
{
    gPokemonStoragePtr->rngTarget.list = *GetList();
}

static void RemoveTarget(u32 index)
{
    struct RngTargetList *list = GetList();

    list->count--;
    for (; index < list->count; index++)
        list->targets[index] = list->targets[index + 1];
    StoreList();
}

u32 RngList_GetCount(void)
{
    return GetList()->count;
}

void RngList_HandleHit(u32 type, u32 advances)
{
    struct RngTargetList *list = GetList();
    u32 i;

    for (i = 0; i < list->count; i++)
    {
        if (list->targets[i].type == type && list->targets[i].advances == advances && list->targets[i].seed == gRngSeed)
        {
            RemoveTarget(i);
            return;
        }
    }
}

void RngList_StopAutomatic(void)
{
    GetList()->isAutomatic = FALSE;
    StoreList();
}

static void MakeTarget(const struct RngListedTarget *target)
{
    RngHud_SetTarget(target->type, target->advances, target->seed == 0);
    gPokemonStoragePtr->rngTarget.seed = target->seed;
}

static bool32 IsCurrentTarget(const struct RngListedTarget *target)
{
    const struct RngTarget *current = &gPokemonStoragePtr->rngTarget;

    return current->active
        && current->type == target->type
        && current->advances == target->advances
        && current->seed == target->seed;
}

bool32 RngList_Add(const struct RngListedTarget *target)
{
    struct RngTargetList *list = GetList();
    bool32 isCurrentListed = FALSE;
    s32 i;

    if (list->count == RNG_TARGET_LIST_SIZE)
        return FALSE;
    if (list->count == 0)
        list->isAutomatic = TRUE;

    for (i = 0; i < list->count; i++)
        isCurrentListed |= IsCurrentTarget(&list->targets[i]);

    // Sorted by advances
    for (i = list->count; i > 0 && list->targets[i - 1].advances > target->advances; i--)
        list->targets[i] = list->targets[i - 1];
    list->targets[i] = *target;
    list->count++;
    StoreList();

    // This one comes before the one that the player is already aiming for
    if (list->isAutomatic && isCurrentListed && target->seed == gPokemonStoragePtr->rngTarget.seed
     && target->advances < gPokemonStoragePtr->rngTarget.advances)
        MakeTarget(target);
    return TRUE;
}

void RngList_Update(u32 advances)
{
    const struct RngTarget *current = &gPokemonStoragePtr->rngTarget;
    struct RngTargetList *list = GetList();
    u32 i;

    if (!list->isAutomatic || list->count == 0)
        return;
    if (current->active && current->seed == gRngSeed && advances < current->advances + OLD_TARGET_WAIT)
        return;

    for (i = 0; i < list->count; i++)
    {
        const struct RngListedTarget *target = &list->targets[i];

        if (target->seed == gRngSeed && target->advances > advances + RngHud_GetDelay(target->type) + NEXT_TARGET_WAIT)
        {
            MakeTarget(target);
            return;
        }
    }
}

static void PadTo(u8 **end, u8 *column)
{
    while (*end < column)
        *(*end)++ = CHAR_SPACE;
}

static u8 *AddNatureAndShiny(u8 *dest, u32 nature, bool32 isShiny)
{
    dest = RngText_AddString(dest, gNatureNamePointers[nature]);
    if (isShiny)
        dest = RngText_AddString(dest, sText_Shiny);
    return dest;
}

static u32 GetEntryColor(u32 index, bool32 isShiny)
{
    if (index == sCursor)
        return RNG_MENU_COLOR_SELECTED;
    return isShiny ? RNG_MENU_COLOR_SHINY : RNG_MENU_COLOR_TEXT;
}

// Moves what comes after the advances
static u32 GetExtraDigits(u32 advances)
{
    return RngText_IsWide(advances) ? RNG_ADVANCE_DIGITS - RNG_FRAME_DIGITS : 0;
}

static void DrawListTime(u32 index)
{
    const struct RngListedTarget *target = &GetList()->targets[index];
    u32 row = ROW_FIRST + index * ROWS_PER_ENTRY;
    u32 column = TIME_COLUMN + GetExtraDigits(target->advances);
    u32 color = GetEntryColor(index, target->isShiny);
    u8 text[TEXT_SIZE];

    if (target->seed == gRngSeed)
    {
        RngMenu_DrawTime(row, column, target->advances, RngHud_GetAdvances(), color);
        return;
    }
    // For example after the next reset
    *RngText_AddHex(RngText_AddString(text, sText_OtherSeed) - 1, target->seed, 4) = EOS;
    RngMenu_DrawTextAt(row, column, text, RNG_MENU_COLOR_DISABLED, RNG_MENU_COLOR_BG);
}

static void DrawListEntry(u32 index)
{
    const struct RngListedTarget *target = &GetList()->targets[index];
    u32 row = ROW_FIRST + index * ROWS_PER_ENTRY;
    u32 color = GetEntryColor(index, target->isShiny);
    u8 text[TEXT_SIZE];
    u8 *end = text;

    *end++ = (index == sCursor) ? CHAR_GREATER_THAN : CHAR_SPACE;
    end = RngText_AddAdvances(end, target->advances);
    PadTo(&end, &text[SPECIES_COLUMN + GetExtraDigits(target->advances)]);
    if (target->species != SPECIES_NONE)
        end = RngText_AddString(end, gSpeciesNames[target->species]);
    *end = EOS;
    RngMenu_DrawRow(row, text, IsCurrentTarget(target) ? RNG_MENU_COLOR_RAISED : color);
    DrawListTime(index);

    end = text;
    *end++ = CHAR_SPACE;
    if (target->type != RNG_TYPE_EGG_IVS)
        end = AddNatureAndShiny(end, target->nature, target->isShiny);
    PadTo(&end, &text[TYPE_COLUMN]);
    end = RngText_AddString(end, sTypeNames[target->type]);
    PadTo(&end, &text[MAP_COLUMN]);
    GetMapName(end, Overworld_GetMapHeaderByGroupAndId(target->mapGroup, target->mapNum)->regionMapSectionId, 0);
    RngMenu_DrawRow(row + 1, text, color);
}

static void DrawListPage(void)
{
    const struct RngTargetList *list = GetList();
    u32 i;

    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, sText_ListTitle, RNG_MENU_COLOR_TEXT);
    if (list->count == 0)
        RngMenu_DrawRow(ROW_FIRST, sText_ListEmpty, RNG_MENU_COLOR_SELECTED);
    for (i = 0; i < list->count; i++)
        DrawListEntry(i);
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, list->isAutomatic ? sText_AutoOn : sText_AutoOff, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_ListHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngList_OpenPage(u8 taskId)
{
    sCursor = 0;
    DrawListPage();
    gTasks[taskId].func = Task_ListPage;
}

static void Task_ListPage(u8 taskId)
{
    struct RngTargetList *list = GetList();

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngTools_OpenPage(taskId);
    }
    else if (JOY_NEW(START_BUTTON))
    {
        PlaySE(SE_SELECT);
        list->isAutomatic ^= TRUE;
        StoreList();
        DrawListPage();
    }
    else if (list->count == 0)
    {
        return;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SUCCESS);
        MakeTarget(&list->targets[sCursor]);
        DrawListPage();
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        RemoveTarget(sCursor);
        if (sCursor != 0 && sCursor >= list->count)
            sCursor--;
        DrawListPage();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, list->count, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawListPage();
    }
    else
    {
        // The time goes on
        u32 index = sTimeTimer++ % list->count;

        DrawListTime(index);
        RngMenu_CopyRows(ROW_FIRST + index * ROWS_PER_ENTRY, 1);
    }
}

static void DrawLogEntry(u32 index)
{
    const struct RngLogEntry *entry = &RngId_GetKept()->log[index];
    u32 row = ROW_FIRST + index * ROWS_PER_ENTRY;
    u32 color = entry->isShiny ? RNG_MENU_COLOR_SHINY : RNG_MENU_COLOR_TEXT;
    u8 text[TEXT_SIZE];
    u8 *end = text;

    *end++ = CHAR_SPACE;
    end = RngText_AddAdvances(end, entry->advances);
    if (entry->hasTarget)
    {
        if (RngText_IsWide(entry->advances)) // The sign alone has to do
            end++;
        else
            end = RngText_AddString(end, sText_Off);
        end[-1] = (entry->offset < 0) ? CHAR_HYPHEN : CHAR_PLUS;
        end = RngText_AddDecimal(end, abs(entry->offset), 5);
        if (entry->offset == 0)
            color = RNG_MENU_COLOR_SELECTED;
    }
    else
    {
        end = RngText_AddString(end, RngText_IsWide(entry->advances) ? sText_NoTargetShort : sText_NoTarget);
    }
    PadTo(&end, &text[SPECIES_COLUMN + 1]);
    end = RngText_AddString(end, sTypeNames[entry->type]);
    if (entry->species != SPECIES_NONE)
    {
        PadTo(&end, &text[SPECIES_COLUMN + 11]);
        end = RngText_AddString(end, gSpeciesNames[entry->species]);
    }
    *end = EOS;
    RngMenu_DrawRow(row, text, color);

    end = text;
    PadTo(&end, &text[SPECIES_COLUMN + 11]);
    if (entry->species != SPECIES_NONE)
        end = AddNatureAndShiny(end, entry->nature, FALSE);
    if (entry->isShiny)
        RngText_AddString(&text[SPECIES_COLUMN + 1], sText_Shiny);
    *end = EOS;
    RngMenu_DrawRow(row + 1, text, color);
}

static void DrawLogPage(void)
{
    const struct RngKept *kept = RngId_GetKept();
    u8 text[TEXT_SIZE];
    u8 *end;
    u32 targetCount = 0;
    u32 exactCount = 0;
    u32 i;

    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, sText_LogTitle, RNG_MENU_COLOR_TEXT);
    if (kept->logCount == 0)
        RngMenu_DrawRow(ROW_FIRST, sText_LogEmpty, RNG_MENU_COLOR_SELECTED);
    for (i = 0; i < kept->logCount; i++)
    {
        DrawLogEntry(i);
        if (kept->log[i].hasTarget)
        {
            targetCount++;
            if (kept->log[i].offset == 0)
                exactCount++;
        }
    }

    if (targetCount != 0)
    {
        end = RngText_AddString(text, sText_Exact);
        end = RngText_AddDecimal(end, exactCount, 1);
        end = RngText_AddString(end, sText_Of);
        end = RngText_AddDecimal(end, targetCount, 1);
        *end = EOS;
        RngMenu_DrawRow(RNG_MENU_ROW_INFO, text, RNG_MENU_COLOR_TEXT);
    }
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_LogHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngLog_OpenPage(u8 taskId)
{
    DrawLogPage();
    gTasks[taskId].func = Task_LogPage;
}

static void Task_LogPage(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngTools_OpenPage(taskId);
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngId_GetKept()->logCount = 0;
        DrawLogPage();
    }
}
