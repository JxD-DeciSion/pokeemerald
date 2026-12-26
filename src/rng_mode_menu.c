#include "global.h"
#include "main.h"
#include "main_menu.h"
#include "palette.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Choice between the modes at the start of a new game

#define ROW_FIRST_MODE 5
#define ROWS_PER_MODE  5

static EWRAM_DATA u8 sMode = RNG_MODE_EASY;
static EWRAM_DATA bool8 sIsChosen = FALSE;

static void Task_ChooseMode(u8 taskId);

static const u8 sText_Title[] = _("NEW GAME");
static const u8 sText_Question[] = _("CHOOSE HOW TO PLAY");
static const u8 sText_Help[] = _("A:START  B:BACK");

static const u8 sModeTexts[RNG_MODE_COUNT][2][3][40] =
{
    [RNG_MODE_EASY] =
    {
        {_(" EASY"), _("  YOUR TID AND SID ARE SHOWN"), _("  AND USED FOR RNG SEARCHES")},
        {_(">EASY"), _("  YOUR TID AND SID ARE SHOWN"), _("  AND USED FOR RNG SEARCHES")},
    },
    [RNG_MODE_NORMAL] =
    {
        {_(" NORMAL"), _("  THE CLASSIC EXPERIENCE. FIND OUT"), _("  YOUR SID YOURSELF")},
        {_(">NORMAL"), _("  THE CLASSIC EXPERIENCE. FIND OUT"), _("  YOUR SID YOURSELF")},
    },
    [RNG_MODE_CLOCK] =
    {
        {_(" EASY WITH CLOCK"), _("  LIKE EASY. THERE IS A NEW SEED"), _("  EACH TIME YOU CONTINUE")},
        {_(">EASY WITH CLOCK"), _("  LIKE EASY. THERE IS A NEW SEED"), _("  EACH TIME YOU CONTINUE")},
    },
};

static void DrawPage(void)
{
    u32 mode, line;

    FillWindowPixelBuffer(0, PIXEL_FILL(RNG_MENU_COLOR_BG));
    RngMenu_DrawRow(RNG_MENU_ROW_TITLE, sText_Title, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_TITLE + 2, sText_Question, RNG_MENU_COLOR_TEXT);
    for (mode = 0; mode < ARRAY_COUNT(sModeTexts); mode++)
    {
        for (line = 0; line < ARRAY_COUNT(sModeTexts[mode][0]); line++)
        {
            RngMenu_DrawRow(ROW_FIRST_MODE + mode * ROWS_PER_MODE + line,
                            sModeTexts[mode][mode == sMode][line],
                            (mode == sMode) ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT);
        }
    }
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_Help, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void CB2_InitRngModeMenu(void)
{
    sMode = RNG_MODE_EASY;
    RngMenu_InitScreen(DrawPage, Task_ChooseMode);
}

static void Task_Exit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(sIsChosen ? CB2_StartNewGameBirchSpeech : CB2_ReinitMainMenu);
    }
}

static void Task_ChooseMode(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sIsChosen = JOY_NEW(A_BUTTON) != 0;
        if (sIsChosen)
            RngId_ChooseMode(sMode);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_Exit;
    }
    else if (JOY_NEW(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sMode = RngMenu_Cycle(sMode, RNG_MODE_COUNT, JOY_NEW(DPAD_UP) ? -1 : 1);
        DrawPage();
    }
}
