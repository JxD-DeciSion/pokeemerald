#include "global.h"
#include "bg.h"
#include "gpu_regs.h"
#include "main.h"
#include "main_menu.h"
#include "menu.h"
#include "nuzlocke.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Asks before a new game whether to play by the rules of a Nuzlocke

#define FRAME_TILE    0x1D0
#define FRAME_PALETTE 14
#define TEXT_PALETTE  15
#define ANSWERS_Y     96

enum {
    ANSWER_NO,
    ANSWER_YES,
};

static EWRAM_DATA bool8 sIsChosen = FALSE;
static EWRAM_DATA u8 sAnswer = 0; // Or MENU_B_PRESSED

static void Task_ChooseAnswer(u8 taskId);

static const u8 sText_Question[] = _(
    "Do you want to play a NUZLOCKE?\n"
    "· You may only catch the first wild\n"
    "  POKéMON that you meet in an area.\n"
    "· A POKéMON that faints can't be\n"
    "  healed anymore.\n"
    "The rules start with the POKéDEX.");
static const u8 sText_Answers[] = _("NO, PLAY AS USUAL\nYES, PLAY A NUZLOCKE");

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    }
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 2,
        .width = 28,
        .height = 16,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 1
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 sBgColor[] = {RGB(17, 18, 31)};

static void CB2_NuzlockeMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_NuzlockeMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitNuzlockeMenu(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    DmaClear16(3, PLTT, PLTT_SIZE);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();

    LoadPalette(sBgColor, BG_PLTT_ID(0), sizeof(sBgColor));
    LoadUserWindowBorderGfx(0, FRAME_TILE, BG_PLTT_ID(FRAME_PALETTE));
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(TEXT_PALETTE), PLTT_SIZE_4BPP);
    DrawStdFrameWithCustomTileAndPalette(0, FALSE, FRAME_TILE, FRAME_PALETTE);
    AddTextPrinterParameterized(0, FONT_NORMAL, sText_Question, 8, 0, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, sText_Answers, 16, ANSWERS_Y, TEXT_SKIP_DRAW, NULL);
    InitMenuNormal(0, FONT_NORMAL, 8, ANSWERS_Y, 16, 2, ANSWER_NO);
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
    CopyBgTilemapBufferToVram(0);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    CreateTask(Task_ChooseAnswer, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_NuzlockeMenu);
    SetMainCallback2(CB2_NuzlockeMenu);
}

static void Task_Exit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(sAnswer == (u8)MENU_B_PRESSED ? CB2_ReinitMainMenu : CB2_StartNewGameBirchSpeech);
    }
}

static void Task_ChooseAnswer(u8 taskId)
{
    s8 answer;

    if (gPaletteFade.active)
        return;

    answer = Menu_ProcessInputNoWrap();
    if (answer != MENU_NOTHING_CHOSEN)
    {
        sAnswer = answer;
        sIsChosen = (answer == ANSWER_YES);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_Exit;
    }
}

// The choice is made before the save data for the new game exists
void Nuzlocke_StartNewGame(void)
{
    gSaveBlock2Ptr->comfort.nuzlocke = sIsChosen ? NUZLOCKE_ON : NUZLOCKE_OFF;
    memset(gSaveBlock2Ptr->comfort.nuzlockeAreas, 0, sizeof(gSaveBlock2Ptr->comfort.nuzlockeAreas));
    sIsChosen = FALSE;
}
