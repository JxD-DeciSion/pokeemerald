#include "global.h"
#include "main.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "rng_hud.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/rgb.h"

// The display is made of rows of 32x8 sprites that are written to VRAM and OAM directly.
// It uses the last OAM entries and OBJ tiles, which the sprite system doesn't reach on the
// screens that call RngHud_Draw. If the tiles do get allocated the display hides itself.

#define CHAR_WIDTH        6
#define ROW_CHARS         (DISPLAY_WIDTH / CHAR_WIDTH)
#define SPRITE_WIDTH      32
#define SPRITES_PER_ROW   (DISPLAY_WIDTH / SPRITE_WIDTH + 1)
#define TILES_PER_SPRITE  (SPRITE_WIDTH / TILE_WIDTH)
#define TILES_PER_ROW     (SPRITES_PER_ROW * TILES_PER_SPRITE)

#define FIRST_TILE        (TOTAL_OBJ_TILE_COUNT - ROW_COUNT * TILES_PER_ROW)
#define FIRST_OAM         (128 - ROW_COUNT * SPRITES_PER_ROW)

#define COLOR_BG          1
#define COLOR_TEXT        2

#define PALETTE_NONE      0xFF

#define TOGGLE_HOLD       R_BUTTON
#define TOGGLE_PRESS      SELECT_BUTTON

enum {
    ROW_RNG,
    ROW_HIT,
    ROW_IVS,
    ROW_COUNT
};

struct RngHit
{
    bool8 exists;
    bool8 isShiny;
    u32 advances;
    u32 personality;
    u8 ivs[NUM_STATS]; // In display order
};

static EWRAM_DATA struct RngHit sHit = {0};
static EWRAM_DATA u32 sHitStartState = 0;
static EWRAM_DATA bool8 sHidden = FALSE;      // Turned off by the player
static EWRAM_DATA bool8 sDrawn = FALSE;       // RngHud_Draw ran in this main loop iteration
static EWRAM_DATA bool8 sVisible = FALSE;     // Whether VBlank should show the display
static EWRAM_DATA u8 sPaletteNum = 0;
static EWRAM_DATA u8 sRowsShown = 0;          // Bitfield of rows
static EWRAM_DATA u8 sRowsToCopy = 0;         // Bitfield of rows whose tiles have to go to VRAM
static EWRAM_DATA u8 sText[ROW_COUNT][ROW_CHARS] = {0}; // What sTiles currently shows
static EWRAM_DATA u32 sTiles[ROW_COUNT][TILES_PER_ROW][TILE_SIZE_4BPP / sizeof(u32)] = {0};

static const u8 sText_Adv[] = _("ADV");
static const u8 sText_Seed[] = _("SEED");
static const u8 sText_Rng[] = _("RNG");
static const u8 sText_Hit[] = _("HIT");
static const u8 sText_Pid[] = _("PID");
static const u8 sText_Shiny[] = _("SHINY");
static const u8 sText_Ivs[] = _("IV");

static const u8 sHitIvs[NUM_STATS] =
{
    MON_DATA_HP_IV,
    MON_DATA_ATK_IV,
    MON_DATA_DEF_IV,
    MON_DATA_SPATK_IV,
    MON_DATA_SPDEF_IV,
    MON_DATA_SPEED_IV,
};

enum {
    GLYPH_0,
    GLYPH_A = 10,
    GLYPH_SLASH = 36,
    GLYPH_SPACE,
    GLYPH_COUNT
};

#define GLYPH_HEIGHT 7

// 5x7 font. The lowest bit is the leftmost pixel.
static const u8 sGlyphs[GLYPH_COUNT][GLYPH_HEIGHT] =
{
    {0x0E, 0x11, 0x19, 0x15, 0x13, 0x11, 0x0E}, // 0
    {0x04, 0x06, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
    {0x0E, 0x11, 0x10, 0x08, 0x04, 0x02, 0x1F}, // 2
    {0x1F, 0x08, 0x04, 0x08, 0x10, 0x11, 0x0E}, // 3
    {0x08, 0x0C, 0x0A, 0x09, 0x1F, 0x08, 0x08}, // 4
    {0x1F, 0x01, 0x0F, 0x10, 0x10, 0x11, 0x0E}, // 5
    {0x0C, 0x02, 0x01, 0x0F, 0x11, 0x11, 0x0E}, // 6
    {0x1F, 0x10, 0x08, 0x04, 0x02, 0x02, 0x02}, // 7
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
    {0x0E, 0x11, 0x11, 0x1E, 0x10, 0x08, 0x06}, // 9
    {0x0E, 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11}, // A
    {0x0F, 0x11, 0x11, 0x0F, 0x11, 0x11, 0x0F}, // B
    {0x0E, 0x11, 0x01, 0x01, 0x01, 0x11, 0x0E}, // C
    {0x07, 0x09, 0x11, 0x11, 0x11, 0x09, 0x07}, // D
    {0x1F, 0x01, 0x01, 0x0F, 0x01, 0x01, 0x1F}, // E
    {0x1F, 0x01, 0x01, 0x0F, 0x01, 0x01, 0x01}, // F
    {0x0E, 0x11, 0x01, 0x1D, 0x11, 0x11, 0x1E}, // G
    {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, // H
    {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}, // I
    {0x1C, 0x08, 0x08, 0x08, 0x08, 0x09, 0x06}, // J
    {0x11, 0x09, 0x05, 0x03, 0x05, 0x09, 0x11}, // K
    {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x1F}, // L
    {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}, // M
    {0x11, 0x11, 0x13, 0x15, 0x19, 0x11, 0x11}, // N
    {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, // O
    {0x0F, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x01}, // P
    {0x0E, 0x11, 0x11, 0x11, 0x15, 0x09, 0x16}, // Q
    {0x0F, 0x11, 0x11, 0x0F, 0x05, 0x09, 0x11}, // R
    {0x1E, 0x01, 0x01, 0x0E, 0x10, 0x10, 0x0F}, // S
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}, // T
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, // U
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}, // V
    {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A}, // W
    {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}, // X
    {0x11, 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04}, // Y
    {0x1F, 0x10, 0x08, 0x04, 0x02, 0x01, 0x1F}, // Z
    {0x00, 0x10, 0x08, 0x04, 0x02, 0x01, 0x00}, // /
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // space
};

u32 RngStateToAdvances(u32 state)
{
    // Walk through the bits from lowest to highest. The lowest n bits of the state repeat
    // every 2^n advances, so each bit of the state decides one bit of the result.
    // mult and add always describe 2^i advances in one step.
    u32 mult = ISO_RANDOMIZE1(1) - ISO_RANDOMIZE1(0);
    u32 add = ISO_RANDOMIZE1(0);
    u32 current = 0;
    u32 advances = 0;
    u32 bit;

    for (bit = 1; bit != 0; bit <<= 1)
    {
        if ((current ^ state) & bit)
        {
            current = current * mult + add;
            advances |= bit;
        }
        add *= mult + 1;
        mult *= mult;
    }
    return advances;
}

void RngHud_BeginHit(void)
{
    sHitStartState = gRngValue;
}

void RngHud_EndHit(struct Pokemon *mon)
{
    u32 i;

    sHit.advances = RngStateToAdvances(sHitStartState) - RngStateToAdvances(gRngSeed);
    sHit.personality = GetMonData(mon, MON_DATA_PERSONALITY);
    sHit.isShiny = IsMonShiny(mon);
    for (i = 0; i < NUM_STATS; i++)
        sHit.ivs[i] = GetMonData(mon, sHitIvs[i]);
    sHit.exists = TRUE;
}

void RngHud_HandleInput(void)
{
    // Hide the display once a screen stops drawing it. Lag frames don't get here,
    // so it doesn't flicker on those.
    if (!sDrawn)
        sVisible = FALSE;
    sDrawn = FALSE;

    if ((gMain.heldKeysRaw & TOGGLE_HOLD) && (gMain.newKeysRaw & TOGGLE_PRESS))
    {
        sHidden ^= TRUE;
        // Don't also use the registered item
        gMain.newKeys &= ~TOGGLE_PRESS;
        gMain.newAndRepeatedKeys &= ~TOGGLE_PRESS;
    }
}

static u32 CharToGlyph(u8 c)
{
    if (c >= CHAR_0 && c <= CHAR_9)
        return GLYPH_0 + c - CHAR_0;
    if (c >= CHAR_A && c <= CHAR_Z)
        return GLYPH_A + c - CHAR_A;
    if (c == CHAR_SLASH)
        return GLYPH_SLASH;
    return GLYPH_SPACE;
}

static void DrawChar(u32 row, u32 column, u8 c)
{
    const u8 *glyph = sGlyphs[CharToGlyph(c)];
    u32 x = column * CHAR_WIDTH;
    u32 *tile = sTiles[row][x / TILE_WIDTH];
    u32 shift = (x % TILE_WIDTH) * 4;
    u32 line, i;

    // The first line stays empty as a gap between rows
    for (line = 1; line <= GLYPH_HEIGHT; line++)
    {
        u32 bits = glyph[line - 1];
        u32 pixels = 0;

        for (i = 0; i < CHAR_WIDTH; i++)
        {
            pixels |= ((bits & 1) ? COLOR_TEXT : COLOR_BG) << (i * 4);
            bits >>= 1;
        }

        tile[line] = (tile[line] & ~(0xFFFFFF << shift)) | (pixels << shift);
        if (shift > (TILE_WIDTH - CHAR_WIDTH) * 4)
        {
            // The rest of the character is in the next tile
            u32 *next = &tile[line + TILE_SIZE_4BPP / sizeof(u32)];
            u32 nextShift = 32 - shift;

            *next = (*next & ~(0xFFFFFF >> nextShift)) | (pixels >> nextShift);
        }
    }
}

// Only draws the characters that changed since the last time
static void DrawRow(u32 row, const u8 *text)
{
    u32 i;

    if (sText[row][0] == 0)
        CpuFastFill8(COLOR_BG | (COLOR_BG << 4), sTiles[row], sizeof(sTiles[row]));

    for (i = 0; i < ROW_CHARS; i++)
    {
        u8 c = CHAR_SPACE;

        if (*text != EOS)
            c = *text++;

        // CHAR_SPACE is 0, so remember it as something else to tell it from an unused row
        if (c == CHAR_SPACE)
            c = EOS;

        if (sText[row][i] != c)
        {
            sText[row][i] = c;
            DrawChar(row, i, c);
            sRowsToCopy |= 1 << row;
        }
    }
    sRowsShown |= 1 << row;
}

static u8 *AddLabel(u8 *dest, const u8 *label)
{
    dest = StringCopy(dest, label);
    *dest++ = CHAR_SPACE;
    return dest;
}

static u8 *AddDecimal(u8 *dest, u32 value, u32 digits)
{
    u32 i;

    for (i = digits; i > 0; i--)
    {
        dest[i - 1] = CHAR_0 + value % 10;
        value /= 10;
    }
    dest[digits] = CHAR_SPACE;
    return dest + digits + 1;
}

static u8 *AddHex(u8 *dest, u32 value, u32 digits)
{
    while (digits != 0)
    {
        u32 digit;

        digits--;
        digit = (value >> (digits * 4)) & 0xF;
        *dest++ = (digit < 10) ? CHAR_0 + digit : CHAR_A + digit - 10;
    }
    *dest++ = CHAR_SPACE;
    return dest;
}

static void DrawRngRow(void)
{
    u8 text[ROW_CHARS + 1];
    u8 *end;
    u32 state = gRngValue; // Read once, VBlank changes it

    end = AddLabel(text, sText_Adv);
    end = AddDecimal(end, RngStateToAdvances(state) - RngStateToAdvances(gRngSeed), 10);
    end = AddLabel(end, sText_Seed);
    end = AddHex(end, gRngSeed, 4);
    end = AddLabel(end, sText_Rng);
    end = AddHex(end, state, 8);
    *end = EOS;
    DrawRow(ROW_RNG, text);
}

static void DrawHitRows(void)
{
    u8 text[ROW_CHARS + 1];
    u8 *end;
    u32 i;

    end = AddLabel(text, sText_Hit);
    end = AddDecimal(end, sHit.advances, 10);
    end = AddLabel(end, sText_Pid);
    end = AddHex(end, sHit.personality, 8);
    if (sHit.isShiny)
        end = AddLabel(end, sText_Shiny);
    *end = EOS;
    DrawRow(ROW_HIT, text);

    end = AddLabel(text, sText_Ivs);
    for (i = 0; i < NUM_STATS; i++)
    {
        end = AddDecimal(end, sHit.ivs[i], 2);
        if (i != NUM_STATS - 1)
            end[-1] = CHAR_SLASH;
    }
    StringCopy(end, gNatureNamePointers[GetNatureFromPersonality(sHit.personality)]);
    DrawRow(ROW_IVS, text);
}

static bool32 AreTilesFree(void)
{
    u32 i;

    // The sprite system allocates from the front, so checking one tile per sprite is enough
    for (i = FIRST_TILE; i < TOTAL_OBJ_TILE_COUNT; i += TILES_PER_SPRITE)
    {
        if (SpriteTileAllocBitmapOp(i, 2))
            return FALSE;
    }
    return TRUE;
}

static u32 FindFreePalette(void)
{
    s32 i;

    for (i = 15; i >= gReservedSpritePaletteCount; i--)
    {
        if (GetSpritePaletteTagByPaletteNum(i) == TAG_NONE)
            return i;
    }
    return PALETTE_NONE;
}

void RngHud_Draw(void)
{
    bool32 wasVisible = sVisible;

    sVisible = FALSE; // In case VBlank happens while drawing
    sDrawn = TRUE;

    if (sHidden || !AreTilesFree())
        return;
    sPaletteNum = FindFreePalette();
    if (sPaletteNum == PALETTE_NONE)
        return;

    sRowsShown = 0;
    // The top of the screen is needed for the health boxes in battle, and what matters there is the hit
    if (!gMain.inBattle)
        DrawRngRow();
    if (sHit.exists)
        DrawHitRows();

    // Another screen may have overwritten the tiles
    if (!wasVisible)
        sRowsToCopy = sRowsShown;
    sVisible = TRUE;
}

void RngHud_VBlank(void)
{
    u32 row, i;
    u32 y = 0;
    struct OamData *oam = &((struct OamData *)OAM)[FIRST_OAM];

    if (!sVisible)
        return;

    for (row = 0; row < ROW_COUNT; row++)
    {
        if (!(sRowsShown & (1 << row)))
            continue;

        for (i = 0; i < SPRITES_PER_ROW; i++, oam++)
        {
            // Leave the fourth halfword alone, it belongs to the affine matrices
            u16 *attrs = (u16 *)oam;

            attrs[0] = y | (ST_OAM_H_RECTANGLE << 14);
            attrs[1] = (i * SPRITE_WIDTH) | (ST_OAM_SIZE_1 << 14);
            attrs[2] = (FIRST_TILE + row * TILES_PER_ROW + i * TILES_PER_SPRITE) | (sPaletteNum << 12);
        }
        y += TILE_HEIGHT;
    }

    ((u16 *)OBJ_PLTT)[sPaletteNum * 16 + COLOR_BG] = RGB(3, 3, 6);
    ((u16 *)OBJ_PLTT)[sPaletteNum * 16 + COLOR_TEXT] = RGB_WHITE;

    for (row = 0; row < ROW_COUNT; row++)
    {
        if (sRowsToCopy & (1 << row))
            CpuFastCopy(sTiles[row], (void *)(OBJ_VRAM0 + (FIRST_TILE + row * TILES_PER_ROW) * TILE_SIZE_4BPP), sizeof(sTiles[row]));
    }
    sRowsToCopy = 0;
}
