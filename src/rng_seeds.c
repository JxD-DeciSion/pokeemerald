#include "global.h"
#include "data.h"
#include "main.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_plan.h"
#include "rng_search.h"
#include "rng_seeds.h"
#include "rng_text.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/songs.h"

#define SEEDS_PER_PAGE 10
#define PAGE_COUNT     (RNG_SEEDS_COUNT / SEEDS_PER_PAGE)

#define ROW_STATS    2
#define ROW_FIRST    3
#define ROW_SAME_SID 14
#define ROW_PID      15
#define ROW_CLOCK    16

#define IV_COLUMN     15 // After the seed and the time
#define NATURE_COLUMN 33

struct SpecialSeed
{
    u16 seed;
    u32 advances; // Right before the personality is rolled
};

// The first page has every seed that gives 31 for all IVs within 35 minutes, the second one
// the earliest ones that miss it by a single point. Found by trying all seeds, sorted by advances.
static const struct SpecialSeed sSeeds[RNG_SEEDS_COUNT] =
{
    {0x9A22, 2421},
    {0x448B, 9919},
    {0xBC75, 15061},
    {0x0A16, 19914},
    {0x5433, 37294},
    {0x38F2, 70258},
    {0x9BAF, 70379},
    {0x35D4, 81531},
    {0xA8C0, 113784},
    {0xBDD1, 122701},

    {0x4A60, 4068},
    {0xD8BF, 5825},
    {0xA3F5, 6275},
    {0x02FE, 23385},
    {0x1D31, 24004},
    {0x88ED, 25963},
    {0x1B72, 29596},
    {0x0DBC, 29706},
    {0xABAB, 33018},
    {0xD84D, 33419},
};

static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sClockTimer = 0;

static void Task_SeedsPage(u8 taskId);

static const u8 sText_Perfect[] = _("SPECIAL SEEDS 1/2: PERFECT IVS");
static const u8 sText_AlmostPerfect[] = _("SPECIAL SEEDS 2/2: ONE POINT MISSING");
static const u8 sText_SameSid[] = _("GREEN: SHINY WITH THE SAME SID");
static const u8 sText_Pid[] = _("PID");
static const u8 sText_Sid[] = _("SID");
static const u8 sText_To[] = _("TO");
static const u8 sText_Clock[] = _("NEXT TIME FROM THE CLOCK IN");
static const u8 sText_TimeHelp[] = _("THE TIME COUNTS FROM CONTINUING THE GAME");
static const u8 sText_Help[] = _("A:CHOOSE  SELECT:SEED 0000  B:BACK");

u32 RngSeeds_GetSeed(u32 index)
{
    return sSeeds[index].seed;
}

u32 RngSeeds_GetAdvances(u32 index)
{
    return sSeeds[index].advances;
}

u32 RngSeeds_Find(u32 seed)
{
    u32 i;

    for (i = 0; i < RNG_SEEDS_COUNT; i++)
    {
        if (sSeeds[i].seed == seed)
            break;
    }
    return i;
}

static u32 GetPersonality(u32 index, u8 *ivs)
{
    u32 low = ISO_RANDOMIZE1(RngHud_AdvancesToState(sSeeds[index].seed, sSeeds[index].advances));
    u32 high = ISO_RANDOMIZE1(low);
    u32 first = ISO_RANDOMIZE1(high);
    u32 second = ISO_RANDOMIZE1(first);

    RngSearch_RollsToIvs(first >> 16, second >> 16, ivs);
    return (high & 0xFFFF0000) | (low >> 16);
}

u32 RngSeeds_GetPersonality(u32 index)
{
    u8 ivs[NUM_STATS];

    return GetPersonality(index, ivs);
}

u8 *RngSeeds_AddIvs(u8 *dest, u32 index)
{
    u8 ivs[NUM_STATS];

    GetPersonality(index, ivs);
    return RngText_AddIvs(dest, ivs);
}

// The TID and SID that make it shiny have this XOR, without the lowest bits
static u32 GetIdGroup(u32 personality)
{
    return (HIHALF(personality) ^ LOHALF(personality)) / RNG_PLAN_IDS_PER_GROUP;
}

static void DrawSeed(u32 index)
{
    u8 selectedIvs[NUM_STATS];
    u8 ivs[NUM_STATS];
    u32 personality = GetPersonality(index, ivs);
    u32 row = ROW_FIRST + index % SEEDS_PER_PAGE;
    u32 color = RNG_MENU_COLOR_TEXT;
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;
    u32 nature = GetNatureFromPersonality(personality);

    if (index == sCursor)
        color = RNG_MENU_COLOR_SELECTED;
    else if (GetIdGroup(personality) == GetIdGroup(GetPersonality(sCursor, selectedIvs)))
        color = RNG_MENU_COLOR_RAISED;

    *end++ = (index == sCursor) ? CHAR_GREATER_THAN : CHAR_SPACE;
    end = RngText_AddHex(end, sSeeds[index].seed, 4);
    end = RngText_AddTime(end, sSeeds[index].advances);
    end = RngText_AddIvs(end, ivs);
    end = RngText_AddString(end, gNatureNamePointers[nature]);
    end[-1] = EOS;
    RngMenu_DrawRow(row, text, color);
    RngMenu_ColorIvs(row, IV_COLUMN, ivs, nature);
    RngMenu_DrawNatureName(row, NATURE_COLUMN, nature);
}

static u8 *AddClockTime(u8 *dest, u32 seconds)
{
    dest = RngText_AddDecimal(dest, seconds / 3600, 2);
    dest[-1] = CHAR_COLON;
    dest = RngText_AddDecimal(dest, seconds / 60 % 60, 2);
    dest[-1] = CHAR_COLON;
    return RngText_AddDecimal(dest, seconds % 60, 2);
}

static void DrawClock(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = RngText_AddString(text, sText_Clock);

    end = AddClockTime(end, RngId_GetSecondsToClockSeed(sSeeds[sCursor].seed));
    *end = EOS;
    RngMenu_DrawRow(ROW_CLOCK, text, RNG_MENU_COLOR_DISABLED);
    RngMenu_CopyRows(ROW_CLOCK, 1);
}

static void DrawPage(void)
{
    const struct RngIdFilter *idFilter = RngId_GetFilter();
    u32 page = sCursor / SEEDS_PER_PAGE;
    u8 ivs[NUM_STATS];
    u32 personality = GetPersonality(sCursor, ivs);
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 i;

    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, (page == 0) ? sText_Perfect : sText_AlmostPerfect, RNG_MENU_COLOR_SELECTED);
    RngMenu_DrawStatNames(ROW_STATS, IV_COLUMN, GetNatureFromPersonality(personality));
    for (i = page * SEEDS_PER_PAGE; i < (page + 1) * SEEDS_PER_PAGE; i++)
        DrawSeed(i);

    RngMenu_DrawRow(ROW_SAME_SID, sText_SameSid, RNG_MENU_COLOR_RAISED);
    end = RngText_AddString(text, sText_Pid);
    end = RngText_AddHex(end, personality, 8);
    if (idFilter->hasTid)
    {
        u32 sid = (GetIdGroup(personality) ^ (idFilter->tid / RNG_PLAN_IDS_PER_GROUP)) * RNG_PLAN_IDS_PER_GROUP;

        end = RngText_AddString(end, sText_Sid);
        end = RngText_AddDecimal(end, sid, 5);
        end = RngText_AddString(end, sText_To);
        end = RngText_AddDecimal(end, sid + RNG_PLAN_IDS_PER_GROUP - 1, 5);
    }
    *end = EOS;
    RngMenu_DrawRow(ROW_PID, text, RNG_MENU_COLOR_TEXT);
    DrawClock();
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, sText_TimeHelp, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_Help, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngSeeds_OpenPage(u8 taskId)
{
    u32 index = RngSeeds_Find(RngPlan_GetSettings()->seed);

    if (index != RNG_SEEDS_COUNT)
        sCursor = index;
    DrawPage();
    gTasks[taskId].func = Task_SeedsPage;
}

static void Task_SeedsPage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | SELECT_BUTTON))
    {
        PlaySE(SE_SUCCESS);
        if (JOY_NEW(A_BUTTON))
            RngPlan_SetSeed(sSeeds[sCursor].seed, sSeeds[sCursor].advances);
        else
            RngPlan_SetSeed(0, 0);
        RngMenu_ReturnToFilters(taskId);
    }
    else if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngMenu_ReturnToFilters(taskId);
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, RNG_SEEDS_COUNT, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawPage();
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON))
    {
        PlaySE(SE_SELECT);
        sCursor = RngMenu_Cycle(sCursor, RNG_SEEDS_COUNT, SEEDS_PER_PAGE);
        DrawPage();
    }
    else if (sClockTimer++ % 16 == 0)
    {
        DrawClock();
    }
}
