#include "global.h"
#include "fieldmap.h"
#include "main.h"
#include "metatile_behavior.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_tools.h"
#include "sound.h"
#include "task.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/songs.h"

#define ROW_NAMES      3
#define ROW_FIRST_SPOT 4
#define ROW_FACING     12

// Of the map, which has a pixel for each metatile
#define MAP_LEFT 192
#define MAP_TOP  10

static void Task_FeebasPage(u8 taskId);

static const u8 sText_Title[] = _("FEEBAS TILES OF ROUTE 119");
static const u8 sText_Names[] = _("FROM WHERE YOU STAND:");
static const u8 sText_Left[] = _("LEFT");
static const u8 sText_Right[] = _("RIGHT");
static const u8 sText_Up[] = _("UP");
static const u8 sText_Down[] = _("DOWN");
static const u8 sText_Facing[] = _("THERE IS ONE IN FRONT OF YOU");
static const u8 sText_NotFacing[] = _("THERE IS NONE IN FRONT OF YOU");
static const u8 sText_Rods[] = _("ANY ROD: EVERY SECOND BITE");
static const u8 sText_Trend[] = _("THEY MOVE WITH DEWFORDS TREND");
static const u8 sText_You[] = _("RED: YOU  YELLOW: FEEBAS");
static const u8 sText_Help[] = _("B:BACK");

static void DrawDot(s32 x, s32 y, u32 color)
{
    FillWindowPixelRect(0, PIXEL_FILL(color), MAP_LEFT + x - 1, MAP_TOP + y - 1, 3, 3);
}

static void DrawMap(const struct Coords16 *spots)
{
    s32 width = gMapHeader.mapLayout->width;
    s32 height = gMapHeader.mapLayout->height;
    s32 x, y, start;
    u32 i;

    FillWindowPixelRect(0, PIXEL_FILL(RNG_MENU_COLOR_DISABLED), MAP_LEFT, MAP_TOP, width, height);
    for (y = 0; y < height; y++)
    {
        // Draw as much of the water as possible at once
        for (x = 0, start = 0; x <= width; x++)
        {
            if (x < width && MetatileBehavior_IsSurfableAndNotWaterfall(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET)))
                continue;
            if (x > start)
                FillWindowPixelRect(0, PIXEL_FILL(RNG_MENU_COLOR_NATURE_SPATK), MAP_LEFT + start, MAP_TOP + y, x - start, 1);
            start = x + 1;
        }
    }
    for (i = 0; i < NUM_FEEBAS_SPOTS; i++)
        DrawDot(spots[i].x, spots[i].y, RNG_MENU_COLOR_SELECTED);
    DrawDot(gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y, RNG_MENU_COLOR_LOWERED);
}

static u8 *AddDistance(u8 *dest, s32 distance, const u8 *before, const u8 *after)
{
    dest = RngText_AddDecimal(dest, abs(distance), 3);
    return RngText_AddString(dest, (distance < 0) ? before : after);
}

void RngFeebas_OpenPage(u8 taskId)
{
    struct Coords16 spots[NUM_FEEBAS_SPOTS];
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    bool32 isFacing = IsFacingFeebasSpot();
    u32 i;

    GetFeebasSpotCoords(spots);
    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, sText_Title, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(ROW_NAMES, sText_Names, RNG_MENU_COLOR_DISABLED);
    for (i = 0; i < NUM_FEEBAS_SPOTS; i++)
    {
        end = text;
        *end++ = CHAR_SPACE;
        end = AddDistance(end, spots[i].x - gSaveBlock1Ptr->pos.x, sText_Left, sText_Right);
        while (end < &text[13])
            *end++ = CHAR_SPACE;
        end = AddDistance(end, spots[i].y - gSaveBlock1Ptr->pos.y, sText_Up, sText_Down);
        *end = EOS;
        RngMenu_DrawRow(ROW_FIRST_SPOT + i, text, RNG_MENU_COLOR_TEXT);
    }
    RngMenu_DrawRow(ROW_FACING, isFacing ? sText_Facing : sText_NotFacing, isFacing ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(ROW_FACING + 2, sText_Rods, RNG_MENU_COLOR_DISABLED);
    RngMenu_DrawRow(ROW_FACING + 3, sText_Trend, RNG_MENU_COLOR_DISABLED);
    RngMenu_DrawRow(ROW_FACING + 4, sText_You, RNG_MENU_COLOR_DISABLED);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_Help, RNG_MENU_COLOR_DISABLED);
    DrawMap(spots);
    CopyWindowToVram(0, COPYWIN_GFX);
    gTasks[taskId].func = Task_FeebasPage;
}

static void Task_FeebasPage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngTools_OpenPage(taskId);
    }
}
