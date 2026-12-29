#ifndef GUARD_RNG_MENU_H
#define GUARD_RNG_MENU_H

#include "task.h"

#define RNG_FRAME_DIGITS 7
#define RNG_FRAME_MAX    9999999

// For entering any advance until the RNG repeats itself
#define RNG_ADVANCE_DIGITS      10
#define RNG_ADVANCE_MAX         0xFFFFFFFF
#define RNG_ADVANCE_FIRST_DIGIT (RNG_ADVANCE_DIGITS - RNG_FRAME_DIGITS) // To start with, because the ones before it are rarely needed

#define RNG_MENU_ROW_TITLE      0
#define RNG_MENU_ROW_STATUS     1
#define RNG_MENU_ROW_FIRST_ITEM 2
#define RNG_MENU_ROW_INFO       18
#define RNG_MENU_ROW_HELP       19

enum {
    RNG_MENU_COLOR_BG = 1,
    RNG_MENU_COLOR_TEXT,
    RNG_MENU_COLOR_SELECTED,
    RNG_MENU_COLOR_DISABLED,
    RNG_MENU_COLOR_SHINY,
    RNG_MENU_COLOR_RAISED,
    RNG_MENU_COLOR_LOWERED,
    RNG_MENU_COLOR_NATURE_ATK, // Natures by the stat that they raise
    RNG_MENU_COLOR_NATURE_DEF,
    RNG_MENU_COLOR_NATURE_SPEED,
    RNG_MENU_COLOR_NATURE_SPATK,
    RNG_MENU_COLOR_NATURE_SPDEF,
    RNG_MENU_COLOR_TYPE,       // Different for each result
};

void OpenRngMenu(void);       // From the overworld, while the player can move
void CB2_InitRngIdMenu(void); // From the main menu, returns there
void RngIdMenu_SelectSearch(void);
void CB2_InitRngPlanMenu(void); // From the Trainer ID menu, returns there

void CB2_InitRngModeMenu(void); // Before a new game, continues with the Nuzlocke menu or returns to the main menu

void RngMenu_ReturnToFilters(u8 taskId);

// Shared by the menus
void RngMenu_InitScreen(void (*drawPage)(void), TaskFunc inputTask);
void RngMenu_ClearPage(void); // Also draws the title
void RngMenu_DrawRow(u32 row, const u8 *text, u32 color);
void RngMenu_DrawTextAt(u32 row, u32 column, const u8 *text, u32 color, u32 bgColor); // Over what is already there
void RngMenu_DrawNatureName(u32 row, u32 column, u32 nature); // In the color of the stat that it raises
void RngMenu_DrawStatNames(u32 row, u32 column, u32 nature);
void RngMenu_ColorIvs(u32 row, u32 column, const u8 *ivs, u32 nature); // Over IVs that are already there
void RngMenu_CopyRows(u32 row, u32 count);
void RngMenu_DrawNothingFound(void);
void RngMenu_DrawTime(u32 row, u32 column, u32 advances, u32 now, u32 color); // From now until the advances
void RngMenu_DrawAdvances(u32 now); // Below the results
void RngMenu_DrawProgress(bool32 searching, u32 advances, u32 column);
u32 RngMenu_ChangeDigit(u32 value, u32 base, u32 digit, u32 digitCount, u32 max, s32 change); // The first digit is 0
u32 RngMenu_Cycle(u32 value, u32 count, s32 change);

#endif // GUARD_RNG_MENU_H
