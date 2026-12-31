#include "global.h"

#if DEBUG

#include "bg.h"
#include "debug_start.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "list_menu.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "nuzlocke.h"
#include "overworld.h"
#include "palette.h"
#include "rtc.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Starts a new game at a chosen point of the story, to test features without playing up to them.
// The save file only changes when the player saves, and the game asks before it replaces another one

#define FRAME_TILE    0x200
#define FRAME_PALETTE 14
#define TEXT_PALETTE  15
#define ARROW_TAG     2000
#define MAX_SHOWED    7
#define NORMAL_GAME   0

enum {
    WIN_TITLE,
    WIN_LIST,
};

#define tListTaskId  data[0]
#define tArrowTaskId data[1]

struct DebugStart
{
    const u8 *name;
    const u8 *script; // In data/scripts/debug_starts.inc
    u16 map;
    s8 x, y;
    bool8 nuzlocke;
};

extern const u8 DebugStart_EventScript_LilycoveHarbor[];
extern const u8 DebugStart_EventScript_Kanto[];
extern const u8 DebugStart_EventScript_Champion[];
extern const u8 DebugStart_EventScript_BattleFrontier[];
extern const u8 DebugStart_EventScript_DayCare[];
extern const u8 DebugStart_EventScript_Evolutions[];
extern const u8 DebugStart_EventScript_League[];
extern const u8 DebugStart_EventScript_FiveBadges[];
extern const u8 DebugStart_EventScript_Pokedex[];

static EWRAM_DATA u8 sChosenStart = 0;
static EWRAM_DATA u16 sScrollOffset = 0;

static void Task_ChooseStart(u8 taskId);

static const u8 sText_Title[] = _("DEBUG: WHERE TO START?");
static const u8 sText_PlayerName[] = _("DEBUG");
static const u8 sText_NormalGame[] = _("USUAL NEW GAME");
static const u8 sText_LilycoveHarbor[] = _("LILYCOVE HARBOR: SHIP TO KANTO");
static const u8 sText_Kanto[] = _("KANTO: VERMILION CITY");
static const u8 sText_Champion[] = _("AFTER THE LEAGUE: AT HOME");
static const u8 sText_BattleFrontier[] = _("BATTLE FRONTIER");
static const u8 sText_DayCare[] = _("DAY CARE: BREEDING");
static const u8 sText_Evolutions[] = _("EVOLUTIONS WITHOUT TRADES");
static const u8 sText_League[] = _("BEFORE THE ELITE FOUR");
static const u8 sText_FiveBadges[] = _("MAUVILLE CITY: 5 BADGES");
static const u8 sText_Pokedex[] = _("OLDALE TOWN: 0 BADGES");
static const u8 sText_Nuzlocke[] = _("OLDALE TOWN: NUZLOCKE");

static const struct DebugStart sDebugStarts[] =
{
    [NORMAL_GAME] = {sText_NormalGame},
    {sText_LilycoveHarbor, DebugStart_EventScript_LilycoveHarbor, MAP_LILYCOVE_CITY_HARBOR, 11, 12},
    {sText_Kanto, DebugStart_EventScript_Kanto, MAP_VERMILION_CITY, 15, 7},
    {sText_Champion, DebugStart_EventScript_Champion, MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 4, 3},
    {sText_BattleFrontier, DebugStart_EventScript_BattleFrontier, MAP_BATTLE_FRONTIER_OUTSIDE_EAST, 3, 52},
    {sText_DayCare, DebugStart_EventScript_DayCare, MAP_ROUTE117, 51, 6},
    {sText_Evolutions, DebugStart_EventScript_Evolutions, MAP_MAUVILLE_CITY, 22, 6},
    {sText_League, DebugStart_EventScript_League, MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 9, 9},
    {sText_FiveBadges, DebugStart_EventScript_FiveBadges, MAP_MAUVILLE_CITY, 22, 6},
    {sText_Pokedex, DebugStart_EventScript_Pokedex, MAP_OLDALE_TOWN, 6, 17},
    {sText_Nuzlocke, DebugStart_EventScript_Pokedex, MAP_OLDALE_TOWN, 6, 17, TRUE},
};

static EWRAM_DATA struct ListMenuItem sListItems[ARRAY_COUNT(sDebugStarts)] = {0};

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
    [WIN_TITLE] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 28,
        .height = 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 1
    },
    [WIN_LIST] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 5,
        .width = 28,
        .height = MAX_SHOWED * 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 1 + 28 * 2
    },
    DUMMY_WIN_TEMPLATE
};

static const struct ListMenuTemplate sListTemplate =
{
    .items = sListItems,
    .moveCursorFunc = ListMenuDefaultCursorMoveFunc,
    .itemPrintFunc = NULL,
    .totalItems = ARRAY_COUNT(sDebugStarts),
    .maxShowed = MAX_SHOWED,
    .windowId = WIN_LIST,
    .header_X = 0,
    .item_X = 8,
    .cursor_X = 0,
    .upText_Y = 1,
    .cursorPal = 2,
    .fillValue = 1,
    .cursorShadowPal = 3,
    .lettersSpacing = 0,
    .itemVerticalPadding = 0,
    .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
    .fontId = FONT_NORMAL,
    .cursorKind = CURSOR_BLACK_ARROW
};

static const u16 sBgColor[] = {RGB(17, 18, 31)};

static void CB2_DebugStartMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_DebugStartMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitDebugStartMenu(void)
{
    u32 i;
    u8 taskId;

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
    FreeAllSpritePalettes();

    LoadPalette(sBgColor, BG_PLTT_ID(0), sizeof(sBgColor));
    LoadUserWindowBorderGfx(0, FRAME_TILE, BG_PLTT_ID(FRAME_PALETTE));
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(TEXT_PALETTE), PLTT_SIZE_4BPP);
    DrawStdFrameWithCustomTileAndPalette(WIN_TITLE, FALSE, FRAME_TILE, FRAME_PALETTE);
    DrawStdFrameWithCustomTileAndPalette(WIN_LIST, FALSE, FRAME_TILE, FRAME_PALETTE);
    AddTextPrinterParameterized(WIN_TITLE, FONT_NORMAL, sText_Title, 8, 0, TEXT_SKIP_DRAW, NULL);

    for (i = 0; i < ARRAY_COUNT(sDebugStarts); i++)
    {
        sListItems[i].name = sDebugStarts[i].name;
        sListItems[i].id = i;
    }
    gMultiuseListMenuTemplate = sListTemplate;
    sScrollOffset = 0;
    StartTimer1(); // For the Trainer ID, like on the naming screen
    taskId = CreateTask(Task_ChooseStart, 0);
    gTasks[taskId].tListTaskId = ListMenuInit(&gMultiuseListMenuTemplate, 0, 0);
    gTasks[taskId].tArrowTaskId = AddScrollIndicatorArrowPairParameterized(SCROLL_ARROW_UP, 216, 44, 148,
        ARRAY_COUNT(sDebugStarts) - MAX_SHOWED, ARROW_TAG, ARROW_TAG, &sScrollOffset);
    PutWindowTilemap(WIN_TITLE);
    PutWindowTilemap(WIN_LIST);
    CopyWindowToVram(WIN_TITLE, COPYWIN_FULL);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
    CopyBgTilemapBufferToVram(0);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_DebugStartMenu);
    SetMainCallback2(CB2_DebugStartMenu);
}

static void Task_Exit(u8 taskId)
{
    MainCallback next;

    if (gPaletteFade.active)
        return;

    if (sChosenStart == (u8)LIST_CANCEL)
        next = CB2_ReinitMainMenu;
    else if (sChosenStart == NORMAL_GAME)
        next = CB2_InitNuzlockeMenu;
    else
        next = CB2_NewDebugGame;

    DestroyListMenuTask(gTasks[taskId].tListTaskId, NULL, NULL);
    RemoveScrollIndicatorArrowPair(gTasks[taskId].tArrowTaskId);
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    SetMainCallback2(next);
}

static void Task_ChooseStart(u8 taskId)
{
    s32 chosen;

    if (gPaletteFade.active)
        return;

    chosen = ListMenu_ProcessInput(gTasks[taskId].tListTaskId);
    ListMenuGetScrollAndRow(gTasks[taskId].tListTaskId, &sScrollOffset, NULL);
    if (chosen != LIST_NOTHING_CHOSEN)
    {
        PlaySE(SE_SELECT);
        sChosenStart = chosen;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_Exit;
    }
}

// Like the wall clock at home
static void SetClock(void)
{
    RtcInitLocalTimeOffset(12, 0);
    gSaveBlock2Ptr->lastBerryTreeUpdate = gLocalTime;
    FlagSet(FLAG_SYS_CLOCK_SET);
}

// Called by the overworld in place of the intro, after the data for a new game was set up
void DebugStart_InitNewGame(void)
{
    const struct DebugStart *start = &sDebugStarts[sChosenStart];

    gSaveBlock2Ptr->playerGender = MALE;
    StringCopy(gSaveBlock2Ptr->playerName, sText_PlayerName);
    SeedRngAndSetTrainerId();
    NewGameInitData();
    SetClock();
    RunScriptImmediately(start->script);
    // Only for the save right after the HALL OF FAME
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    if (start->nuzlocke)
        gSaveBlock2Ptr->comfort.nuzlocke = NUZLOCKE_ON;
    SetWarpDestination(MAP_GROUP(start->map), MAP_NUM(start->map), WARP_ID_NONE, start->x, start->y);
    WarpIntoMap();
}

#endif // DEBUG
