#include "global.h"
#include "bg.h"
#include "comfort.h"
#include "event_object_lock.h"
#include "international_string_util.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "menu.h"
#include "registered_items.h"
#include "rng_hud.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/items.h"
#include "constants/songs.h"

// With COMFORT_MULTI_SELECT, several items can be registered for the SELECT button.
// The first one is where the original game has its only one, so the option can be turned off anytime

#define MAX_REGISTERED_ITEMS (1 + (int)ARRAY_COUNT(gSaveBlock1Ptr->comfortItems.registeredItems))

#define tWindowId               data[0]
#define tUsingRegisteredKeyItem data[3] // Same as in item_use.c

static u16 *GetRegisteredItemPtr(u32 index)
{
    if (index == 0)
        return &gSaveBlock1Ptr->registeredItem;
    return &gSaveBlock1Ptr->comfortItems.registeredItems[index - 1];
}

static u32 GetNumSlots(void)
{
    return Comfort_IsOn(COMFORT_MULTI_SELECT) ? MAX_REGISTERED_ITEMS : 1;
}

bool32 IsItemRegistered(u16 itemId)
{
    u32 i;

    if (itemId == ITEM_NONE)
        return FALSE;

    for (i = 0; i < GetNumSlots(); i++)
    {
        if (*GetRegisteredItemPtr(i) == itemId)
            return TRUE;
    }
    return FALSE;
}

// Forgets the items that the player doesn't have anymore, moves the others to the front and counts them
u32 UpdateRegisteredItems(void)
{
    u32 i;
    u32 count = 0;

    for (i = 0; i < GetNumSlots(); i++)
    {
        u16 itemId = *GetRegisteredItemPtr(i);

        *GetRegisteredItemPtr(i) = ITEM_NONE;
        if (itemId != ITEM_NONE && !IsItemRegistered(itemId) && CheckBagHasItem(itemId, 1))
            *GetRegisteredItemPtr(count++) = itemId;
    }
    return count;
}

// Returns FALSE if there is no room for another item
bool32 ToggleRegisteredItem(u16 itemId)
{
    u32 i, count;

    for (i = 0; i < GetNumSlots(); i++)
    {
        if (*GetRegisteredItemPtr(i) == itemId)
        {
            *GetRegisteredItemPtr(i) = ITEM_NONE;
            UpdateRegisteredItems();
            return TRUE;
        }
    }

    count = UpdateRegisteredItems();
    if (!Comfort_IsOn(COMFORT_MULTI_SELECT))
        count = 0; // Replaces the other one
    else if (count == MAX_REGISTERED_ITEMS)
        return FALSE;
    *GetRegisteredItemPtr(count) = itemId;
    return TRUE;
}

void SwapRegisteredBikes(void)
{
    u32 i;

    for (i = 0; i < MAX_REGISTERED_ITEMS; i++)
    {
        u16 *itemId = GetRegisteredItemPtr(i);

        if (*itemId == ITEM_MACH_BIKE)
            *itemId = ITEM_ACRO_BIKE;
        else if (*itemId == ITEM_ACRO_BIKE)
            *itemId = ITEM_MACH_BIKE;
    }
}

static void Task_ChooseRegisteredItem(u8 taskId)
{
    s8 input = Menu_ProcessInputNoWrap();

    if (JOY_NEW(SELECT_BUTTON) && input == MENU_NOTHING_CHOSEN)
    {
        PlaySE(SE_SELECT);
        input = MENU_B_PRESSED;
    }
    if (input == MENU_NOTHING_CHOSEN)
        return;

    ClearStdWindowAndFrameToTransparent(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);
    DestroyTask(taskId);

    if (input == MENU_B_PRESSED)
    {
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
    }
    else
    {
        gSpecialVar_ItemId = *GetRegisteredItemPtr(input);
        taskId = CreateTask(GetItemFieldFunc(gSpecialVar_ItemId), 8);
        gTasks[taskId].tUsingRegisteredKeyItem = TRUE;
    }
}

// The menu is opened with SELECT, which would close it in the same frame
static void Task_WaitForNextFrame(u8 taskId)
{
    gTasks[taskId].func = Task_ChooseRegisteredItem;
}

// The player has to be locked already. UpdateRegisteredItems has to be called before
void ShowRegisteredItemsMenu(void)
{
    struct WindowTemplate template;
    u32 i, count, width;
    u8 windowId, taskId;
    u32 top = RngHud_IsVisible() ? 5 : 1; // The RNG display has up to four rows

    width = 0;
    for (count = 0; count < GetNumSlots() && *GetRegisteredItemPtr(count) != ITEM_NONE; count++)
        width = max(width, GetStringWidth(FONT_NORMAL, GetItemName(*GetRegisteredItemPtr(count)), 0));

    LoadMessageBoxAndBorderGfx();
    width = (8 + width + 7) / 8;
    template = CreateWindowTemplate(0, 29 - width, top, width, count * 2, 15, 100);
    windowId = AddWindow(&template);
    PutWindowTilemap(windowId);
    DrawStdWindowFrame(windowId, FALSE);
    for (i = 0; i < count; i++)
        AddTextPrinterParameterized(windowId, FONT_NORMAL, GetItemName(*GetRegisteredItemPtr(i)), 8, i * 16 + 1, TEXT_SKIP_DRAW, NULL);
    InitMenuInUpperLeftCornerNormal(windowId, count, 0);
    CopyWindowToVram(windowId, COPYWIN_FULL);

    taskId = CreateTask(Task_WaitForNextFrame, 8);
    gTasks[taskId].tWindowId = windowId;
}
