#ifndef GUARD_RNG_MENU_H
#define GUARD_RNG_MENU_H

#include "task.h"

#define RNG_MENU_ROW_TITLE      0
#define RNG_MENU_ROW_STATUS     1
#define RNG_MENU_ROW_FIRST_ITEM 2
#define RNG_MENU_ROW_INFO       17
#define RNG_MENU_ROW_HELP       19

enum {
    RNG_MENU_COLOR_BG = 1,
    RNG_MENU_COLOR_TEXT,
    RNG_MENU_COLOR_SELECTED,
    RNG_MENU_COLOR_DISABLED,
    RNG_MENU_COLOR_SHINY,
};

void OpenRngMenu(void);       // From the overworld, while the player can move
void CB2_InitRngIdMenu(void); // From the main menu, returns there

void CB2_InitRngModeMenu(void); // Before a new game, continues with it or returns to the main menu

// From the RNG menu to entering the Trainer ID and back
void RngIdMenu_StartEntering(u8 taskId);
void RngMenu_ReturnFromEntering(u8 taskId);

// Shared by the menus
void RngMenu_InitScreen(void (*drawPage)(void), TaskFunc inputTask);
void RngMenu_ClearPage(void); // Also draws the title
void RngMenu_DrawRow(u32 row, const u8 *text, u32 color);
void RngMenu_CopyRows(u32 row, u32 count);
void RngMenu_DrawNothingFound(void);
void RngMenu_DrawProgress(bool32 searching, u32 advances);
u32 RngMenu_Cycle(u32 value, u32 count, s32 change);

#endif // GUARD_RNG_MENU_H
