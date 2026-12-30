#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "data.h"
#include "daycare.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_menu.h"
#include "rng_plan.h"
#include "rng_search.h"
#include "rng_seeds.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "rng_tools.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "starter_choose.h"
#include "strings.h"
#include "task.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/abilities.h"
#include "constants/characters.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Two pages: the filters for a search, and its results.
// Choosing a result makes it the target that the RNG display counts down to.
// Everything that doesn't belong to a search is on another page, see rng_tools.c.

#define SCREEN_COLUMNS (DISPLAY_WIDTH / TILE_WIDTH)
#define SCREEN_ROWS    (DISPLAY_HEIGHT / TILE_HEIGHT)

#define VALUE_COLUMN   14

// The most entries that a map can have: each slot of each type, one per type for any species, Feebas for
// each rod, the starters and those that are met in a fixed place
#define MAX_STATIC_MONS 3
#define MAX_MAP_MONS (MAX_STATIC_MONS + 3 + NUM_LAND_MONS_ENCOUNTER_SLOTS + 2 * NUM_WATER_MONS_ENCOUNTER_SLOTS + NUM_FISHING_MONS_ENCOUNTER_SLOTS + 6 + STARTER_MON_COUNT)

#define ROW_FIRST_RESULT 2
#define ROWS_PER_RESULT  2
#define STAT_NAME_COLUMN 4  // After "IV "
#define MAX_IV_COLUMN    (VALUE_COLUMN + 6)
#define SUM_COLUMN       19 // After the names of the stats
#define PROGRESS_COLUMN  23
#define TIME_COLUMN      9  // After the advances of a result
#define SPECIES_COLUMN   18
#define GENDER_COLUMN    33
#define WIDE_TIME_COLUMN    12 // The same after advances with more digits
#define WIDE_SPECIES_COLUMN 21
#define WIDE_GENDER_COLUMN  34
#define POWER_COLUMN     18 // Below the results
#define ABILITY_COLUMN   28
#define RESET_COLUMN     30
#define ADVANCES_COLUMN  29
#define NATURE_NAME_LENGTH 7
#define GROUP_SIZE_COLUMN 35
#define GROUP_SID_COLUMN 23
#define TYPE_COLOR_PALETTES RNG_SEARCH_MAX_RESULTS

enum {
    ITEM_TYPE,
    ITEM_SPECIES,
    ITEM_SPECIAL,
    ITEM_NATURE,
    ITEM_GENDER,
    ITEM_ABILITY,
    ITEM_FIRST_IV,
    ITEM_HIDDEN_POWER = ITEM_FIRST_IV + NUM_STATS,
    ITEM_FROM,
    ITEM_SEARCH,
    ITEM_TARGET,
    ITEM_COUNT,

    // Only when planning a new game, instead of some of the others
    ITEM_PLACE = ITEM_COUNT,
    ITEM_IV_SUM,
    ITEM_WITHIN,
    ITEM_COUNT_WITH_PLAN
};

static const u8 sPlanItems[ITEM_COUNT] =
{
    ITEM_TYPE,
    ITEM_PLACE,
    ITEM_SPECIES,
    ITEM_NATURE,
    ITEM_GENDER,
    ITEM_ABILITY,
    ITEM_FIRST_IV,
    ITEM_FIRST_IV + 1,
    ITEM_FIRST_IV + 2,
    ITEM_FIRST_IV + 3,
    ITEM_FIRST_IV + 4,
    ITEM_FIRST_IV + 5,
    ITEM_IV_SUM,
    ITEM_HIDDEN_POWER,
    ITEM_WITHIN,
    ITEM_SEARCH,
};

// Used like a result of RngSearch_Start
#define STATUS_NO_FRAME (RNG_SEARCH_EGG_WAITING + 1)

static EWRAM_DATA struct RngFilter sFilter = {0}; // Stays the same when opening the menu again
static EWRAM_DATA struct RngFilterExtra sExtra = {0};
static EWRAM_DATA u16 sLastMap = 0;            // Plus 1
static EWRAM_DATA u8 sCursor = 0;
static EWRAM_DATA u8 sResultCursor = 0;
static EWRAM_DATA u8 sGroupCursor = 0; // To go back to
static EWRAM_DATA u8 sTimeTimer = 0;
static EWRAM_DATA bool8 sIsEditingFrame = FALSE;
static EWRAM_DATA u8 sFrameDigit = 0;
static EWRAM_DATA u32 sFrame = 0;
static EWRAM_DATA u8 sStatus = 0;
static EWRAM_DATA u8 sSearchTimer = 0;
static EWRAM_DATA bool8 sIsPlan = FALSE; // For a new game, see rng_plan.c

static void CB2_InitRngMenu(void);
static void Task_OpenRngMenu(u8 taskId);
static void Task_Filters(u8 taskId);
static void Task_EditFrame(u8 taskId);
static void Task_Results(u8 taskId);
static void Task_PlanResults(u8 taskId);
static void Task_Exit(u8 taskId);

static const u8 sText_Title[] = _("RNG SEARCH");
static const u8 sText_Tid[] = _("TID");
static const u8 sText_Sid[] = _("SID");
static const u8 sText_Adv[] = _("ADV");
static const u8 sText_Delay[] = _("DELAY");
static const u8 sText_Any[] = _("ANY");
static const u8 sText_OnlyShiny[] = _("ONLY SHINY");
static const u8 sText_Mirage[] = _("FOR MIRAGE ISLAND");
static const u8 sText_Male[] = _("MALE ♂");
static const u8 sText_Female[] = _("FEMALE ♀");
static const u8 sText_MaleSign[] = _("♂");
static const u8 sText_FemaleSign[] = _("♀");
static const u8 sText_FirstAbility[] = _("FIRST");
static const u8 sText_SecondAbility[] = _("SECOND");
static const u8 sText_To[] = _("TO");
static const u8 sText_AnyType[] = _("ANY TYPE");
static const u8 sText_Power[] = _("POWER");
static const u8 sText_IvHelp[] = _("LEFT/RIGHT:LOWEST  R+LEFT/RIGHT:HIGHEST");
static const u8 sText_PowerHelp[] = _("LEFT/RIGHT:TYPE  R+LEFT/RIGHT:POWER");
static const u8 sText_MirageHelp[] = _("TAKE IT ALONG TODAY AND SEE THE ISLAND");
static const u8 sText_ResetOptions[] = _("L+R:RESET");
static const u8 sText_Listed[] = _("ADDED TO THE TARGET LIST");
static const u8 sText_ListFull[] = _("THE TARGET LIST IS FULL");
static const u8 sText_NotListed[] = _("NOT POSSIBLE FOR LAID EGGS");
static const u8 sText_None[] = _("-");
static const u8 sText_ChooseMon[] = _("CHOOSE FROM THIS MAP");
static const u8 sText_NoMonsHere[] = _("NO WILD ONES HERE");
static const u8 sText_NothingFound[] = _("NOTHING FOUND");
static const u8 sText_HasStarter[] = _("YOU ALREADY HAVE YOUR STARTER");
static const u8 sText_NoTarget[] = _("NONE");
static const u8 sText_FrameHelp[] = _("A:ENTER  LEFT/RIGHT:SHIFT  SELECT:NONE");
static const u8 sText_NoShift[] = _("   ");
static const u8 sText_Shift[] = _("SHIFT");
static const u8 sText_FrameEditHelp[] = _("CONTROL PAD:CHANGE  A:OK  B:CANCEL");
static const u8 sText_NoFrame[] = _("SEARCH FOR EGGS INSTEAD");
static const u8 sText_Now[] = _("NOW");
static const u8 sText_Reset[] = _("NEXT RESET");
static const u8 sText_FilterHelp[] = _("A:SEARCH  START:MORE  B:EXIT");
static const u8 sText_ResultHelp[] = _("A:TARGET SELECT:LIST R:MORE");
static const u8 sText_Searching[] = _("SEARCHING");
static const u8 sText_SearchedTo[] = _("SEARCHED");
static const u8 sText_Dots[] = _("...");
static const u8 sText_Sum[] = _("SUM");
static const u8 sText_Passed[] = _("PASSED  ");
static const u8 sText_Shiny[] = _("SHINY");
static const u8 sText_Level[] = _("LV");
static const u8 sText_Egg[] = _("EGG CHANCE");
static const u8 sText_NextCheck[] = _("%  NEXT CHECK IN");
static const u8 sText_Steps[] = _("STEPS");
static const u8 sText_NoMons[] = _("NOTHING TO FIND THAT WAY HERE");
static const u8 sText_NoFeebas[] = _("NOT IN FRONT OF A FEEBAS TILE");
static const u8 sText_NoEggPossible[] = _("NO PAIR IN THE DAY CARE");
static const u8 sText_NoEggWaiting[] = _("NO EGG IS WAITING");
static const u8 sText_EggWaiting[] = _("AN EGG IS ALREADY WAITING");

static const u8 sText_PlanFilterHelp[] = _("A:SEARCH  START:SPECIAL SEEDS  B:BACK");
static const u8 sText_PlanInfo[] = _("AFTER SAVING AND RESETTING IN A NEW GAME");
static const u8 sText_StartSeed[] = _("START SEED");
static const u8 sText_IvSumHelp[] = _("LEFT/RIGHT:1  R+LEFT/RIGHT:10  MAX 186");
static const u8 sText_FirstRoute[] = _("ON THE FIRST ROUTE");
static const u8 sText_Minutes[] = _("MINUTES");
static const u8 sText_GroupsHelp[] = _("A:SHOW SELECT:SORT R:MORE");
static const u8 sText_GroupHelp[] = _("A:FIND THE SID  B:BACK");
static const u8 sText_AnyTid[] = _("WITH ANY TID");
static const u8 sSortNames[RNG_PLAN_SORT_MODES][17] =
{
    [RNG_PLAN_SORT_IVS] = _("BEST IVS FIRST"),
    [RNG_PLAN_SORT_COUNT] = _("MOST FIRST"),
    [RNG_PLAN_SORT_ADVANCES] = _("EARLIEST FIRST"),
};

static const u8 sText_Plus[] = _("+");
static const u8 sText_Minus[] = _("-");

// In the order of gRngIvOrder
static const u8 sStatNames[NUM_STATS][4] = {_("HP"), _("ATK"), _("DEF"), _("SPA"), _("SPD"), _("SPE")};
static const u8 sShortStatNames[NUM_STATS][3] = {_("HP"), _("AT"), _("DF"), _("SA"), _("SD"), _("SP")};

static const u8 sItemNames[ITEM_COUNT_WITH_PLAN][13] =
{
    [ITEM_TYPE] = _("TYPE"),
    [ITEM_SPECIES] = _("POKEMON"),
    [ITEM_SPECIAL] = _("SPECIAL"),
    [ITEM_NATURE] = _("NATURE"),
    [ITEM_GENDER] = _("GENDER"),
    [ITEM_ABILITY] = _("ABILITY"),
    [ITEM_FIRST_IV] = _("IV HP"),
    [ITEM_FIRST_IV + 1] = _("IV ATK"),
    [ITEM_FIRST_IV + 2] = _("IV DEF"),
    [ITEM_FIRST_IV + 3] = _("IV SPA"),
    [ITEM_FIRST_IV + 4] = _("IV SPD"),
    [ITEM_FIRST_IV + 5] = _("IV SPE"),
    [ITEM_HIDDEN_POWER] = _("HIDDEN POWER"),
    [ITEM_FROM] = _("START AT"),
    [ITEM_SEARCH] = _("SEARCH"),
    [ITEM_TARGET] = _("TARGET FRAME"),
    [ITEM_PLACE] = _("PLACE"),
    [ITEM_IV_SUM] = _("IV SUM"),
    [ITEM_WITHIN] = _("WITHIN"),
};

static const u8 sTypeNames[RNG_TYPE_COUNT][20] =
{
    [RNG_TYPE_STATIC] = _("GIFT OR FIXED"),
    [RNG_TYPE_GRASS] = _("WILD GRASS OR CAVE"),
    [RNG_TYPE_SURF] = _("WILD SURFING"),
    [RNG_TYPE_OLD_ROD] = _("WILD OLD ROD"),
    [RNG_TYPE_GOOD_ROD] = _("WILD GOOD ROD"),
    [RNG_TYPE_SUPER_ROD] = _("WILD SUPER ROD"),
    [RNG_TYPE_ROCK_SMASH] = _("WILD ROCK SMASH"),
    [RNG_TYPE_EGG] = _("EGG LAID"),
    [RNG_TYPE_EGG_IVS] = _("EGG PICKED UP"),
    [RNG_TYPE_STARTER] = _("STARTER"),
};

static const u8 *const sStatusTexts[] =
{
    [RNG_SEARCH_NO_MONS] = sText_NoMons,
    [RNG_SEARCH_NO_FEEBAS] = sText_NoFeebas,
    [RNG_SEARCH_NO_EGG_POSSIBLE] = sText_NoEggPossible,
    [RNG_SEARCH_NO_EGG_WAITING] = sText_NoEggWaiting,
    [STATUS_NO_FRAME] = sText_NoFrame,
    [RNG_SEARCH_HAS_STARTER] = sText_HasStarter,
    [RNG_SEARCH_EGG_WAITING] = sText_EggWaiting,
};

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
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
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = SCREEN_COLUMNS,
        .height = SCREEN_ROWS,
        .paletteNum = 0,
        .baseBlock = 1
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 sPalette[] =
{
    RGB(3, 3, 6),
    [RNG_MENU_COLOR_BG] = RGB(3, 3, 6),
    [RNG_MENU_COLOR_TEXT] = RGB_WHITE,
    [RNG_MENU_COLOR_SELECTED] = RGB(31, 28, 6),
    [RNG_MENU_COLOR_DISABLED] = RGB(13, 13, 17),
    [RNG_MENU_COLOR_SHINY] = RGB(10, 29, 31),
    [RNG_MENU_COLOR_RAISED] = RGB(8, 30, 8),
    [RNG_MENU_COLOR_LOWERED] = RGB(31, 9, 9),
    [RNG_MENU_COLOR_NATURE_ATK] = RGB(31, 17, 6),
    [RNG_MENU_COLOR_NATURE_DEF] = RGB(27, 23, 12),
    [RNG_MENU_COLOR_NATURE_SPEED] = RGB(31, 17, 25),
    [RNG_MENU_COLOR_NATURE_SPATK] = RGB(12, 20, 31),
    [RNG_MENU_COLOR_NATURE_SPDEF] = RGB(22, 14, 31),
    [RNG_MENU_COLOR_TYPE] = RGB_WHITE,
};

void OpenRngMenu(void)
{
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenRngMenu, 80);
}

static void Task_OpenRngMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        PlayRainStoppingSoundEffect();
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_InitRngMenu);
    }
}

static void VBlankCB_RngMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_RngMenu(void)
{
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    RunTasks(); // Last, because a search takes the rest of the frame
}

void RngMenu_DrawRow(u32 row, const u8 *text, u32 color)
{
    u32 *tiles = (u32 *)(gWindows[0].tileData + row * SCREEN_COLUMNS * TILE_SIZE_4BPP);
    u32 i;

    for (i = 0; i < RNG_TEXT_COLUMNS; i++)
        RngText_DrawChar(tiles, i, (*text != EOS) ? *text++ : CHAR_SPACE, color, RNG_MENU_COLOR_BG);
}

void RngMenu_CopyRows(u32 row, u32 count)
{
    CopyWindowRectToVram(0, COPYWIN_GFX, 0, row, SCREEN_COLUMNS, count);
}

static void DrawTitle(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Title);
    *end++ = CHAR_SPACE;
    end = RngText_AddString(end, sText_Tid);
    end = RngText_AddDecimal(end, RngId_GetTid(), 5);
    end = RngText_AddString(end, sText_Sid);
    end = RngText_AddDecimal(end, RngId_GetSid(), 5);
    end[-1] = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_TITLE, text, RNG_MENU_COLOR_TEXT);
}

void RngMenu_ClearPage(void)
{
    FillWindowPixelBuffer(0, PIXEL_FILL(RNG_MENU_COLOR_BG));
    DrawTitle();
}

static u32 GetShownResultCount(void)
{
    return sIsPlan ? RngPlan_GetResultCount() : RngSearch_GetResultCount();
}

static const struct RngResult *GetShownResult(u32 index)
{
    return sIsPlan ? RngPlan_GetResult(index) : RngSearch_GetResult(index);
}

static u32 GetItemRow(u32 item)
{
    u32 i = item;

    if (sIsPlan)
    {
        for (i = 0; sPlanItems[i] != item; i++)
            ;
    }
    return RNG_MENU_ROW_FIRST_ITEM + i;
}

static void DrawStatusRow(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    if (sIsPlan)
    {
        // A special seed stands out
        end = RngText_AddString(text, sText_StartSeed);
        end = RngText_AddHex(end, RngPlan_GetSettings()->seed, 4);
        *end = EOS;
        RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, (RngPlan_GetSettings()->seed != 0) ? RNG_MENU_COLOR_SHINY : RNG_MENU_COLOR_DISABLED);
        RngMenu_DrawTextAt(RNG_MENU_ROW_STATUS, RESET_COLUMN, sText_ResetOptions, RNG_MENU_COLOR_DISABLED, RNG_MENU_COLOR_BG);
        RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
        return;
    }

    end = RngText_AddString(text, sText_Adv);
    end = RngText_AddDecimal(end, RngHud_GetAdvances(), 10);
    end = RngText_AddString(end, sText_Delay);
    end = RngText_AddDecimal(end, RngHud_GetDelay(sFilter.type), 4);
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, RNG_MENU_COLOR_DISABLED);
    RngMenu_DrawTextAt(RNG_MENU_ROW_STATUS, RESET_COLUMN, sText_ResetOptions, RNG_MENU_COLOR_DISABLED, RNG_MENU_COLOR_BG);
    RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
}

static bool32 CanGetStarter(void)
{
    return sIsPlan || !FlagGet(FLAG_SYS_POKEMON_GET);
}

static bool32 HasMapWildMons(void)
{
    u32 type;

    for (type = RNG_TYPE_GRASS; type <= RNG_TYPE_ROCK_SMASH; type++)
    {
        if (GetCurrentMapWildMons(type) != NULL)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsItemEnabled(u32 item)
{
    if (sIsPlan && item == ITEM_SPECIES)
        return TRUE;

    switch (item)
    {
    case ITEM_PLACE:
        return sFilter.type != RNG_TYPE_STARTER;
    case ITEM_SPECIES:
        return HasMapWildMons() || CanGetStarter() || RngSearch_GetStaticSpecies(0) != SPECIES_NONE;
    case ITEM_GENDER:
        return RngSearch_CanFilterGender(&sFilter);
    case ITEM_ABILITY:
        return RngSearch_CanFilterAbility(&sFilter);
    case ITEM_SPECIAL:
    case ITEM_NATURE:
        return RngSearch_TypeHasPersonality(sFilter.type);
    case ITEM_FROM:
        return RngSearch_TypeCanStartFromReset(sFilter.type);
    case ITEM_TYPE:
    case ITEM_SEARCH:
    case ITEM_TARGET:
        return TRUE;
    default:
        return RngSearch_TypeHasIvs(sFilter.type);
    }
}

// Its name if the species is known
static const u8 *GetAbilityFilterName(void)
{
    if (sFilter.species != SPECIES_NONE)
        return gAbilityNames[gSpeciesInfo[sFilter.species].abilities[sExtra.ability - 1]];
    return (sExtra.ability == 1) ? sText_FirstAbility : sText_SecondAbility;
}

static u8 *AddItemValue(u8 *dest, u32 item)
{
    u32 iv;

    if (item == ITEM_PLACE && !IsItemEnabled(ITEM_PLACE))
        return RngText_AddString(dest, sText_FirstRoute);
    if (item == ITEM_SPECIES && !IsItemEnabled(ITEM_SPECIES))
        return RngText_AddString(dest, sText_NoMonsHere);
    if (!IsItemEnabled(item))
        return RngText_AddString(dest, sText_None);

    switch (item)
    {
    case ITEM_PLACE:
        return RngPlan_AddPlaceName(dest);
    case ITEM_IV_SUM:
        dest = RngText_AddDecimal(dest, RngPlan_GetSettings()->minIvSum, 3);
        return RngText_AddDecimal(RngText_AddString(dest, sText_To), NUM_STATS * MAX_PER_STAT_IVS, 3);
    case ITEM_WITHIN:
        dest = RngText_AddDecimal(dest, RngPlan_GetMinutes(), 3);
        return RngText_AddString(dest, sText_Minutes);
    case ITEM_TYPE:
        return RngText_AddString(dest, sTypeNames[sFilter.type]);
    case ITEM_SPECIES:
        if (!RngSearch_TypeHasSpecies(sFilter.type))
            return RngText_AddString(dest, sText_ChooseMon);
        return RngText_AddString(dest, sFilter.species ? gSpeciesNames[sFilter.species] : sText_Any);
    case ITEM_TARGET:
        if (sIsEditingFrame)
            return RngText_AddDecimal(dest, sFrame, RNG_ADVANCE_DIGITS);
        if (!gPokemonStoragePtr->rngTarget.active)
            dest = RngText_AddString(RngText_AddString(dest, sText_NoTarget) - 1, sText_NoShift);
        else
            dest = RngText_AddAdvances(dest, gPokemonStoragePtr->rngTarget.advances);
        return RngTimer_AddShift(RngText_AddString(dest, sText_Shift));
    case ITEM_SPECIAL:
        if (sFilter.special == RNG_SPECIAL_ANY)
            return RngText_AddString(dest, sText_Any);
        return RngText_AddString(dest, (sFilter.special == RNG_SPECIAL_SHINY) ? sText_OnlyShiny : sText_Mirage);
    case ITEM_GENDER:
        if (sExtra.gender == RNG_GENDER_ANY)
            return RngText_AddString(dest, sText_Any);
        return RngText_AddString(dest, (sExtra.gender == RNG_GENDER_MALE) ? sText_Male : sText_Female);
    case ITEM_ABILITY:
        return RngText_AddString(dest, (sExtra.ability == 0) ? sText_Any : GetAbilityFilterName());
    case ITEM_HIDDEN_POWER:
        dest = RngText_AddString(dest, (sExtra.hiddenPowerType == TYPE_NORMAL) ? sText_AnyType : gTypeNames[sExtra.hiddenPowerType]);
        dest = RngText_AddString(dest, sText_Power);
        dest = RngText_AddDecimal(dest, MIN_HIDDEN_POWER + sExtra.minHiddenPower, 2);
        dest = RngText_AddString(dest, sText_To);
        return RngText_AddDecimal(dest, MAX_HIDDEN_POWER, 2);
    case ITEM_NATURE:
        return RngText_AddString(dest, sFilter.nature ? gNatureNamePointers[sFilter.nature - 1] : sText_Any);
    case ITEM_FROM:
        if (!sFilter.fromReset)
            return RngText_AddString(dest, sText_Now);
        dest = RngText_AddString(dest, sText_Reset);
        if (RngHud_GetOffset() != 0)
            dest = RngText_AddAdvances(RngText_AddString(dest, sText_Plus) - 1, RngHud_GetOffset());
        return dest;
    default:
        iv = item - ITEM_FIRST_IV;
        dest = RngText_AddDecimal(dest, sFilter.minIvs[iv], 2);
        dest = RngText_AddString(dest, sText_To);
        return RngText_AddDecimal(dest, MAX_PER_STAT_IVS - sExtra.maxIvCuts[iv], 2);
    }
}

static const u16 sTypeColors[NUMBER_OF_MON_TYPES] =
{
    [TYPE_NORMAL] = RGB(23, 23, 17),
    [TYPE_FIGHTING] = RGB(29, 11, 8),
    [TYPE_FLYING] = RGB(21, 19, 31),
    [TYPE_POISON] = RGB(24, 12, 24),
    [TYPE_GROUND] = RGB(29, 24, 13),
    [TYPE_ROCK] = RGB(24, 20, 8),
    [TYPE_BUG] = RGB(22, 24, 5),
    [TYPE_GHOST] = RGB(18, 14, 24),
    [TYPE_STEEL] = RGB(23, 23, 27),
    [TYPE_MYSTERY] = RGB_WHITE,
    [TYPE_FIRE] = RGB(31, 16, 6),
    [TYPE_WATER] = RGB(13, 18, 31),
    [TYPE_GRASS] = RGB(15, 26, 10),
    [TYPE_ELECTRIC] = RGB(31, 27, 6),
    [TYPE_PSYCHIC] = RGB(31, 11, 17),
    [TYPE_ICE] = RGB(19, 27, 27),
    [TYPE_DRAGON] = RGB(18, 12, 31),
    [TYPE_DARK] = RGB(20, 16, 14),
};

// Draws text over what is already in the row
void RngMenu_DrawTextAt(u32 row, u32 column, const u8 *text, u32 color, u32 bgColor)
{
    u32 *tiles = (u32 *)(gWindows[0].tileData + row * SCREEN_COLUMNS * TILE_SIZE_4BPP);

    while (*text != EOS)
        RngText_DrawChar(tiles, column++, *text++, color, bgColor);
}

static void DrawSpeciesName(u32 row, u32 column, u32 species)
{
    u16 color = sTypeColors[gSpeciesInfo[species].types[0]];

    LoadPalette(&color, BG_PLTT_ID((row - ROW_FIRST_RESULT) / ROWS_PER_RESULT + 1) + RNG_MENU_COLOR_TYPE, sizeof(color));
    RngMenu_DrawTextAt(row, column, gSpeciesNames[species], RNG_MENU_COLOR_TYPE, RNG_MENU_COLOR_BG);
}

void RngMenu_DrawNatureName(u32 row, u32 column, u32 nature)
{
    u32 i;

    for (i = 0; i < NUM_NATURE_STATS; i++)
    {
        if (gNatureStatTable[nature][i] > 0)
            RngMenu_DrawTextAt(row, column, gNatureNamePointers[nature], RNG_MENU_COLOR_NATURE_ATK + i, RNG_MENU_COLOR_BG);
    }
}

// Returns 1 if the nature raises the stat, -1 if it lowers it, and otherwise 0. The stat is an index of gRngIvOrder.
static s32 GetNatureChange(u32 nature, u32 ivIndex)
{
    // The columns of gNatureStatTable in the order of gRngIvOrder, without HP
    static const u8 sNatureStats[NUM_STATS] = {0, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED};

    if (ivIndex == 0)
        return 0;
    return gNatureStatTable[nature][sNatureStats[ivIndex] - 1];
}

static u32 GetNatureChangeColor(s32 change, u32 neutralColor)
{
    if (change > 0)
        return RNG_MENU_COLOR_RAISED;
    if (change < 0)
        return RNG_MENU_COLOR_LOWERED;
    return neutralColor;
}

// Shows whether the nature raises or lowers the stat that an IV belongs to. The highest IV is drawn on a filled box.
static void ColorIv(u32 row, u32 column, u32 iv, u32 ivIndex, u32 nature)
{
    u8 text[4];
    s32 change = GetNatureChange(nature, ivIndex);

    if (change == 0 && iv != MAX_PER_STAT_IVS)
        return;

    RngText_AddDecimal(text, iv, 2);
    text[2] = EOS;
    if (iv == MAX_PER_STAT_IVS)
        RngMenu_DrawTextAt(row, column, text, RNG_MENU_COLOR_BG, GetNatureChangeColor(change, RNG_MENU_COLOR_SELECTED));
    else
        RngMenu_DrawTextAt(row, column, text, GetNatureChangeColor(change, RNG_MENU_COLOR_TEXT), RNG_MENU_COLOR_BG);
}

void RngMenu_ColorIvs(u32 row, u32 column, const u8 *ivs, u32 nature)
{
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
        ColorIv(row, column + i * 3, ivs[i], i, nature);
}

// For example "+ATK -SPE", or nothing if the nature is neutral
static void DrawNatureChanges(u32 row, u32 column, u32 nature)
{
    s32 change;
    u32 i;

    for (change = 1; change >= -1; change -= 2)
    {
        for (i = 0; i < NUM_STATS; i++)
        {
            if (GetNatureChange(nature, i) == change)
            {
                u32 color = GetNatureChangeColor(change, RNG_MENU_COLOR_TEXT);

                RngMenu_DrawTextAt(row, column, (change > 0) ? sText_Plus : sText_Minus, color, RNG_MENU_COLOR_BG);
                RngMenu_DrawTextAt(row, column + 1, sStatNames[i], color, RNG_MENU_COLOR_BG);
                column += 5;
            }
        }
    }
}

static void DrawItem(u32 item)
{
    u8 text[RNG_TEXT_COLUMNS * 2];
    u8 *end;
    u32 color = RNG_MENU_COLOR_TEXT;

    text[0] = CHAR_SPACE;
    if (item == sCursor)
    {
        text[0] = CHAR_GREATER_THAN;
        color = RNG_MENU_COLOR_SELECTED;
    }
    else if (!IsItemEnabled(item))
    {
        color = RNG_MENU_COLOR_DISABLED;
    }

    end = RngText_AddString(&text[1], sItemNames[item]);
    if (item != ITEM_SEARCH)
    {
        while (end < &text[VALUE_COLUMN])
            *end++ = CHAR_SPACE;
        end = AddItemValue(end, item);
    }
    *end = EOS;
    RngMenu_DrawRow(GetItemRow(item), text, color);
    if (item >= ITEM_FIRST_IV && item < ITEM_FIRST_IV + NUM_STATS && IsItemEnabled(item))
    {
        u32 iv = item - ITEM_FIRST_IV;
        u32 nature = (sFilter.nature != 0 && IsItemEnabled(ITEM_NATURE)) ? sFilter.nature - 1 : NATURE_HARDY;

        RngMenu_DrawTextAt(GetItemRow(item), STAT_NAME_COLUMN, sStatNames[iv], GetNatureChangeColor(GetNatureChange(nature, iv), color), RNG_MENU_COLOR_BG);
        ColorIv(GetItemRow(item), VALUE_COLUMN, sFilter.minIvs[iv], iv, nature);
        ColorIv(GetItemRow(item), MAX_IV_COLUMN, MAX_PER_STAT_IVS - sExtra.maxIvCuts[iv], iv, nature);
    }
    if (item == ITEM_TARGET && sIsEditingFrame)
    {
        // Mark the digit that is being changed
        RngText_DrawChar((u32 *)(gWindows[0].tileData + GetItemRow(item) * SCREEN_COLUMNS * TILE_SIZE_4BPP),
                         VALUE_COLUMN + sFrameDigit, text[VALUE_COLUMN + sFrameDigit], RNG_MENU_COLOR_BG, RNG_MENU_COLOR_SELECTED);
    }
    if (item == ITEM_NATURE && sFilter.nature != 0 && IsItemEnabled(item))
    {
        RngMenu_DrawNatureName(GetItemRow(item), VALUE_COLUMN, sFilter.nature - 1);
        DrawNatureChanges(GetItemRow(item), VALUE_COLUMN + NATURE_NAME_LENGTH + 1, sFilter.nature - 1);
    }
    if (item == ITEM_SPECIES && sFilter.species != SPECIES_NONE)
        DrawSpeciesName(GetItemRow(item), VALUE_COLUMN, sFilter.species);
}

static void DrawInfo(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;

    if (sStatus != RNG_SEARCH_OK)
    {
        end = RngText_AddString(end, sStatusTexts[sStatus]);
    }
    else if (sCursor == ITEM_TARGET)
    {
        end = RngText_AddString(end, sIsEditingFrame ? sText_FrameEditHelp : sText_FrameHelp);
    }
    else if (sCursor >= ITEM_FIRST_IV && sCursor < ITEM_FIRST_IV + NUM_STATS)
    {
        end = RngText_AddString(end, sText_IvHelp);
    }
    else if (sCursor == ITEM_IV_SUM)
    {
        end = RngText_AddString(end, sText_IvSumHelp);
    }
    else if (sCursor == ITEM_HIDDEN_POWER)
    {
        end = RngText_AddString(end, sText_PowerHelp);
    }
    else if (sCursor == ITEM_SPECIAL && sFilter.special == RNG_SPECIAL_MIRAGE)
    {
        end = RngText_AddString(end, sText_MirageHelp);
    }
    else if (sFilter.type == RNG_TYPE_EGG)
    {
        end = RngText_AddString(end, sText_Egg);
        end = RngText_AddDecimal(end, GetDaycareEggChance(), 2);
        end = RngText_AddString(end - 1, sText_NextCheck);
        end = RngText_AddDecimal(end, GetStepsToEggCheck(), 3);
    }
    else if (sIsPlan)
    {
        end = RngText_AddString(end, sText_PlanInfo);
    }
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, text, (sStatus != RNG_SEARCH_OK) ? RNG_MENU_COLOR_SELECTED : RNG_MENU_COLOR_TEXT);
}

static void DrawFilters(void)
{
    u32 i;

    RngMenu_ClearPage();
    DrawStatusRow();
    for (i = 0; i < ITEM_COUNT; i++)
        DrawItem(sIsPlan ? sPlanItems[i] : i);
    DrawInfo();
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sIsPlan ? sText_PlanFilterHelp : sText_FilterHelp, RNG_MENU_COLOR_DISABLED);
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngMenu_DrawStatNames(u32 row, u32 column, u32 nature)
{
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
        RngMenu_DrawTextAt(row, column + i * 3, sShortStatNames[i], GetNatureChangeColor(GetNatureChange(nature, i), RNG_MENU_COLOR_TEXT), RNG_MENU_COLOR_BG);
}

// The names of the stats above the IVs, in the colors for the nature of the selected result
static void DrawStatNames(void)
{
    u32 nature = NATURE_HARDY;

    if (!RngSearch_TypeHasIvs(sFilter.type))
        return;
    if (GetShownResultCount() != 0)
        nature = GetNatureFromPersonality(GetShownResult(sResultCursor)->personality);
    RngMenu_DrawStatNames(RNG_MENU_ROW_STATUS, 1, nature);
    RngMenu_DrawTextAt(RNG_MENU_ROW_STATUS, SUM_COLUMN, sText_Sum, RNG_MENU_COLOR_TEXT, RNG_MENU_COLOR_BG);
}

void RngMenu_DrawTime(u32 row, u32 column, u32 advances, u32 now, u32 color)
{
    u8 text[RNG_TEXT_COLUMNS + 1];

    if (advances >= now)
    {
        *RngText_AddTime(text, advances - now) = EOS;
        RngMenu_DrawTextAt(row, column, text, color, RNG_MENU_COLOR_BG);
    }
    else
    {
        RngMenu_DrawTextAt(row, column, sText_Passed, RNG_MENU_COLOR_DISABLED, RNG_MENU_COLOR_BG);
    }
}

void RngMenu_DrawAdvances(u32 now)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = text;
    if (!RngText_IsWide(now))
        end = RngText_AddString(end, sText_Adv);
    RngText_AddAdvances(end, now)[-1] = EOS;
    RngMenu_DrawTextAt(RNG_MENU_ROW_INFO, ADVANCES_COLUMN, text, RNG_MENU_COLOR_DISABLED, RNG_MENU_COLOR_BG);
}

static u32 GetResultAbility(const struct RngResult *result)
{
    const u8 *abilities = gSpeciesInfo[result->species].abilities;

    // Species with only one ability always have that
    return (abilities[1] != ABILITY_NONE) ? abilities[result->personality & 1] : abilities[0];
}

static void DrawResultHelp(void)
{
    const struct RngResult *result = GetShownResult(sResultCursor);

    if (sIsPlan)
        RngMenu_DrawRow(RNG_MENU_ROW_HELP, RngPlan_IsGroupOpen() ? sText_GroupHelp : sText_GroupsHelp, RNG_MENU_COLOR_DISABLED);
    else
        RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_ResultHelp, RNG_MENU_COLOR_DISABLED);
    if (GetShownResultCount() != 0 && result->species != SPECIES_NONE && RngSearch_TypeHasPersonality(sFilter.type))
        RngMenu_DrawTextAt(RNG_MENU_ROW_HELP, ABILITY_COLUMN, gAbilityNames[GetResultAbility(result)], RNG_MENU_COLOR_TEXT, RNG_MENU_COLOR_BG);
}

static void DrawHiddenPower(const struct RngResult *result)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;
    u32 type;
    u32 power = RngSearch_GetHiddenPower(result->ivs, &type);

    end = RngText_AddString(text, gTypeNames[type]);
    end = RngText_AddDecimal(end, power, 2);
    *end = EOS;
    RngMenu_DrawTextAt(RNG_MENU_ROW_INFO, POWER_COLUMN, text, RNG_MENU_COLOR_TEXT, RNG_MENU_COLOR_BG);
}

// The SIDs that make the selected result shiny, or the order of the list
static void DrawPlanStatus(void)
{
    const struct RngIdFilter *idFilter = RngId_GetFilter();
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end = text;

    if (!RngPlan_IsGroupOpen())
    {
        end = RngText_AddString(end, sSortNames[RngPlan_GetSort()]);
    }
    else if (idFilter->hasTid)
    {
        u32 sid = RngPlan_GetFirstSid(sResultCursor, idFilter->tid);

        end = RngText_AddString(end, sText_Sid);
        end = RngText_AddDecimal(end, sid, 5);
        end = RngText_AddString(end - 1, sText_Minus);
        end = RngText_AddDecimal(end - 1, sid + RNG_PLAN_IDS_PER_GROUP - 1, 5);
    }
    else
    {
        end = RngText_AddString(end, sText_AnyTid);
    }
    end[-1] = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, gText_EmptyString2, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawTextAt(RNG_MENU_ROW_STATUS, GROUP_SID_COLUMN, text, RNG_MENU_COLOR_SHINY, RNG_MENU_COLOR_BG);
}

// How many Pokémon the same SID makes shiny
static void DrawGroupSize(u32 row, u32 index)
{
    static const u8 sText_Times[] = _("X");
    u8 text[RNG_TEXT_COLUMNS + 1];

    if (!sIsPlan || RngPlan_IsGroupOpen())
        return;
    RngText_AddDecimal(RngText_AddString(text, sText_Times) - 1, RngPlan_GetGroupSize(index), 3)[-1] = EOS;
    RngMenu_DrawTextAt(row, GROUP_SIZE_COLUMN, text, RNG_MENU_COLOR_SHINY, RNG_MENU_COLOR_BG);
}

// Everything about the selected result that has no place in the list
static void DrawSelectedResult(void)
{
    const struct RngResult *result = GetShownResult(sResultCursor);
    u32 nature = GetNatureFromPersonality(result->personality);

    if (sIsPlan)
        DrawPlanStatus();
    DrawStatNames();
    RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
    RngMenu_DrawRow(RNG_MENU_ROW_INFO, gNatureNamePointers[nature], RNG_MENU_COLOR_TEXT);
    RngMenu_DrawNatureName(RNG_MENU_ROW_INFO, 0, nature);
    DrawNatureChanges(RNG_MENU_ROW_INFO, NATURE_NAME_LENGTH + 1, nature);
    if (RngSearch_TypeHasIvs(sFilter.type))
        DrawHiddenPower(result);
    if (!sIsPlan)
        RngMenu_DrawAdvances(RngHud_GetAdvances());
    DrawResultHelp();
    RngMenu_CopyRows(RNG_MENU_ROW_INFO, 2);
}

static u32 GetResultColor(u32 index)
{
    if (index == sResultCursor)
        return RNG_MENU_COLOR_SELECTED;
    return GetShownResult(index)->isShiny ? RNG_MENU_COLOR_SHINY : RNG_MENU_COLOR_TEXT;
}

static void DrawResultTime(u32 index)
{
    bool32 fromReset = sFilter.fromReset && RngSearch_TypeCanStartFromReset(sFilter.type);
    u32 advances = GetShownResult(index)->advances;

    RngMenu_DrawTime(ROW_FIRST_RESULT + index * ROWS_PER_RESULT, RngText_IsWide(advances) ? WIDE_TIME_COLUMN : TIME_COLUMN, advances,
                     fromReset ? (sIsPlan ? 0 : RngHud_GetOffset()) : RngHud_GetAdvances(), GetResultColor(index));
}

// The time goes on while the results are shown. One result per frame is enough to keep all of them up to date.
static void UpdateTimes(void)
{
    u32 index = sTimeTimer++ % RNG_SEARCH_MAX_RESULTS;

    if (index < GetShownResultCount())
    {
        DrawResultTime(index);
        RngMenu_CopyRows(ROW_FIRST_RESULT + index * ROWS_PER_RESULT, 1);
    }
    RngMenu_DrawAdvances(RngHud_GetAdvances());
    RngMenu_CopyRows(RNG_MENU_ROW_INFO, 1);
}

static void DrawResult(u32 index)
{
    const struct RngResult *result = GetShownResult(index);
    u32 row = ROW_FIRST_RESULT + index * ROWS_PER_RESULT;
    u32 color = GetResultColor(index);
    u8 text[RNG_TEXT_COLUMNS * 2];
    u8 *end = text;
    u32 nameColumn = 0;
    bool32 isWide = RngText_IsWide(result->advances);
    u32 speciesColumn = isWide ? WIDE_SPECIES_COLUMN : SPECIES_COLUMN;
    u32 genderColumn = isWide ? WIDE_GENDER_COLUMN : GENDER_COLUMN;

    *end++ = (index == sResultCursor) ? CHAR_GREATER_THAN : CHAR_SPACE;
    end = RngText_AddAdvances(end, result->advances);
    while (end < &text[speciesColumn])
        *end++ = CHAR_SPACE; // For the time
    if (result->species != SPECIES_NONE)
    {
        end = RngText_AddString(end, gSpeciesNames[result->species]);
        if (result->level != 0) // An Egg has none
        {
            if (!isWide)
                end = RngText_AddString(end, sText_Level) - 1;
            end = RngText_AddDecimal(end, result->level, 2);
        }
    }
    if (result->isShiny)
    {
        if (result->species != SPECIES_NONE)
        {
            end--; // The level can reach up to the gender
            while (end < &text[genderColumn + 1])
                *end++ = CHAR_SPACE;
        }
        end = RngText_AddString(end, sText_Shiny);
    }
    *end = EOS;
    RngMenu_DrawRow(row, text, color);
    if (result->species != SPECIES_NONE)
    {
        u32 gender = GetGenderFromSpeciesAndPersonality(result->species, result->personality);

        if (gender == MON_MALE)
            RngMenu_DrawTextAt(row, genderColumn, sText_MaleSign, RNG_MENU_COLOR_NATURE_SPATK, RNG_MENU_COLOR_BG);
        else if (gender == MON_FEMALE)
            RngMenu_DrawTextAt(row, genderColumn, sText_FemaleSign, RNG_MENU_COLOR_NATURE_SPEED, RNG_MENU_COLOR_BG);
    }
    if (result->species != SPECIES_NONE)
        DrawSpeciesName(row, speciesColumn, result->species);
    DrawResultTime(index);
    DrawGroupSize(row, index);

    end = text;
    *end++ = CHAR_SPACE;
    if (RngSearch_TypeHasIvs(sFilter.type))
    {
        end = RngText_AddIvs(end, result->ivs);
        end = RngText_AddIvTotal(end, result->ivs);
    }
    if (RngSearch_TypeHasPersonality(sFilter.type))
    {
        nameColumn = end - text;
        end = RngText_AddString(end, gNatureNamePointers[GetNatureFromPersonality(result->personality)]);
        end = RngText_AddHex(end, result->personality, 8);
    }
    *end = EOS;
    RngMenu_DrawRow(row + 1, text, color);
    if (RngSearch_TypeHasPersonality(sFilter.type))
        RngMenu_DrawNatureName(row + 1, nameColumn, GetNatureFromPersonality(result->personality));
    if (RngSearch_TypeHasIvs(sFilter.type))
        RngMenu_ColorIvs(row + 1, 1, result->ivs, GetNatureFromPersonality(result->personality));
    RngMenu_CopyRows(row, ROWS_PER_RESULT);
    if (index == sResultCursor)
        DrawSelectedResult();
}

void RngMenu_DrawNothingFound(void)
{
    RngMenu_DrawRow(ROW_FIRST_RESULT, sText_NothingFound, RNG_MENU_COLOR_SELECTED);
    RngMenu_CopyRows(ROW_FIRST_RESULT, 1);
}

void RngMenu_DrawProgress(bool32 searching, u32 advances, u32 column)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    for (end = text; end < &text[column]; end++)
        *end = CHAR_SPACE;
    if (!RngText_IsWide(advances))
        end = RngText_AddString(end, searching ? sText_Searching : sText_SearchedTo);
    end = RngText_AddAdvances(end, advances);
    if (searching && RngText_IsWide(advances)) // Without space for the word
        end = RngText_AddString(end - 1, sText_Dots);
    *end = EOS;
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, text, RNG_MENU_COLOR_DISABLED);
}

static void DrawResultPage(void)
{
    RngMenu_ClearPage();
    DrawResultHelp();
    CopyWindowToVram(0, COPYWIN_GFX);
}

void RngMenu_InitScreen(void (*drawPage)(void), TaskFunc inputTask)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    DmaClear16(3, PLTT, PLTT_SIZE);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    InitWindows(sWindowTemplates);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    for (i = 0; i <= TYPE_COLOR_PALETTES; i++)
        LoadPalette(sPalette, BG_PLTT_ID(i), sizeof(sPalette));
    PutWindowTilemap(0);
    // Every two rows have their own palette, because there are too many types for one
    for (i = 0; i < TYPE_COLOR_PALETTES; i++)
        PutWindowRectTilemapOverridePalette(0, 0, ROW_FIRST_RESULT + i * ROWS_PER_RESULT, SCREEN_COLUMNS, ROWS_PER_RESULT, i + 1);
    drawPage();
    CopyWindowToVram(0, COPYWIN_FULL);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    CreateTask(inputTask, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_RngMenu);
    SetMainCallback2(CB2_RngMenu);
}

static u32 GetMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum) + 1;
}

// The settings are in the save file, but also survive a reset without saving
static void LoadSettings(void)
{
    struct RngKept *kept = RngId_GetKept();
    const struct RngSettings *saved = &gPokemonStoragePtr->rngTarget.settings;

    // After loading a save file from before going to another map, what was chosen back then fits better
    if (!kept->hasSettings || (kept->settings.map != GetMap() && saved->map == GetMap()))
    {
        kept->settings = *saved;
        kept->filterExtra = gPokemonStoragePtr->rngTarget.filterExtra;
        kept->hasSettings = TRUE;
    }
    sExtra = kept->filterExtra;
    sFilter = kept->settings.filter;
    sLastMap = kept->settings.map;
}

static void StoreSettings(void)
{
    struct RngKept *kept = RngId_GetKept();

    kept->settings.filter = sFilter;
    kept->settings.map = sLastMap;
    kept->filterExtra = sExtra;
    gPokemonStoragePtr->rngTarget.settings = kept->settings;
    gPokemonStoragePtr->rngTarget.filterExtra = sExtra;
}

static void CopySettingsToPlan(void)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();

    settings->filter = sFilter;
    settings->extra = sExtra;
}

static void CopySettingsFromPlan(void)
{
    const struct RngPlanSettings *settings = RngPlan_GetSettings();

    sFilter = settings->filter;
    sExtra = settings->extra;
}

static void ResetTypeOnNewMap(void)
{
    u32 map = GetMap();

    if (map == sLastMap)
        return;

    sLastMap = map;
    sFilter.species = SPECIES_NONE;
    // Keep looking for an Egg, and otherwise start with what is most likely wanted here
    if (sFilter.type == RNG_TYPE_EGG || sFilter.type == RNG_TYPE_EGG_IVS)
        return;
    if (CanGetStarter())
    {
        sFilter.type = RNG_TYPE_STARTER;
        sFilter.species = GetStarterPokemon(0);
        return;
    }
    sFilter.type = RNG_TYPE_GRASS;
    if (GetCurrentMapWildMons(RNG_TYPE_GRASS) == NULL)
    {
        sFilter.type = RNG_TYPE_STATIC;
        sFilter.species = RngSearch_GetStaticSpecies(0);
    }
}

static void CB2_InitRngMenu(void)
{
    sIsPlan = FALSE;
    sStatus = RNG_SEARCH_OK;
    LoadSettings();
    ResetTypeOnNewMap();
    StoreSettings();
    RngMenu_InitScreen(DrawFilters, Task_Filters);
}

void CB2_InitRngPlanMenu(void)
{
    sIsPlan = TRUE;
    sStatus = RNG_SEARCH_OK;
    sCursor = ITEM_TYPE;
    if (!RngPlan_GetSettings()->isSet)
        RngPlan_ResetSettings();
    CopySettingsFromPlan();
    RngMenu_InitScreen(DrawFilters, Task_Filters);
}

u32 RngMenu_Cycle(u32 value, u32 count, s32 change)
{
    return (value + count + change) % count;
}

u32 RngMenu_ChangeDigit(u32 value, u32 base, u32 digit, u32 digitCount, u32 max, s32 change)
{
    u32 place = 1;
    u32 current, i;

    for (i = digit + 1; i < digitCount; i++)
        place *= base;

    current = value / place % base;
    value -= current * place;
    do
    {
        // The first digit of an ID can't always be anything
        current = RngMenu_Cycle(current, base, change);
    } while (current > (max - value) / place);
    return value + current * place;
}

static bool32 IsHeaderOfRoute119(u32 headerId)
{
    return gWildMonHeaders[headerId].mapGroup == MAP_GROUP(MAP_ROUTE119)
        && gWildMonHeaders[headerId].mapNum == MAP_NUM(MAP_ROUTE119);
}

// Goes through all wild Pokémon of the map, and the starters before getting one. The type changes along with them.
static void ChangeSpecies(s32 change)
{
    struct { u16 species; u8 type; } entries[MAX_MAP_MONS];
    u32 type, first, slotCount, i, j;
    u32 count = 0;
    u32 current = MAX_MAP_MONS;
    u32 place = RngPlan_GetSettings()->place; // Only for a plan

    for (i = 0; i < STARTER_MON_COUNT && CanGetStarter() && !(sIsPlan && sFilter.type != RNG_TYPE_STARTER); i++)
    {
        entries[count].species = GetStarterPokemon(i);
        entries[count++].type = RNG_TYPE_STARTER;
    }
    for (i = 0; i < MAX_STATIC_MONS && !sIsPlan && RngSearch_GetStaticSpecies(i) != SPECIES_NONE; i++)
    {
        entries[count].species = RngSearch_GetStaticSpecies(i);
        entries[count++].type = RNG_TYPE_STATIC;
    }

    for (type = RNG_TYPE_GRASS; type <= RNG_TYPE_ROCK_SMASH; type++)
    {
        const struct WildPokemon *mons;
        u32 start = count;

        if (sIsPlan)
            mons = (type == sFilter.type) ? GetHeaderWildMons(place, type) : NULL;
        else
            mons = GetCurrentMapWildMons(type);
        if (mons == NULL)
            continue;

        entries[count].species = SPECIES_NONE;
        entries[count++].type = type;
        GetWildMonSlots(type, &first, &slotCount);
        for (i = first; i < first + slotCount; i++)
        {
            for (j = start; j < count; j++)
            {
                if (entries[j].species == mons[i].species)
                    break;
            }
            if (j == count)
            {
                entries[count].species = mons[i].species;
                entries[count++].type = type;
            }
        }
        if (type >= RNG_TYPE_OLD_ROD && type <= RNG_TYPE_SUPER_ROD
         && (sIsPlan ? IsHeaderOfRoute119(place) : IsOnRoute119()))
        {
            entries[count].species = SPECIES_FEEBAS;
            entries[count++].type = type;
        }
    }

    for (i = 0; i < count; i++)
    {
        if (entries[i].type == sFilter.type && entries[i].species == sFilter.species)
            current = i;
    }
    if (current == MAX_MAP_MONS)
        current = (change > 0) ? 0 : count - 1;
    else
        current = RngMenu_Cycle(current, count, change);
    sFilter.type = entries[current].type;
    sFilter.species = entries[current].species;
}

static void ResetSettings(void)
{
    if (sIsPlan)
    {
        RngPlan_ResetSettings();
        CopySettingsFromPlan();
        sStatus = RNG_SEARCH_OK;
        PlaySE(SE_SUCCESS);
        DrawFilters();
        return;
    }

    memset(&sFilter, 0, sizeof(sFilter));
    memset(&sExtra, 0, sizeof(sExtra));
    sLastMap = 0;
    ResetTypeOnNewMap();
    StoreSettings();
    sStatus = RNG_SEARCH_OK;
    PlaySE(SE_SUCCESS);
    DrawFilters();
}

static void ChangeIvs(u32 iv, s32 change)
{
    s32 lowest = sFilter.minIvs[iv];
    s32 highest = MAX_PER_STAT_IVS - sExtra.maxIvCuts[iv];

    // The other one gives way
    if (JOY_HELD(R_BUTTON))
    {
        highest = RngMenu_Cycle(highest, MAX_PER_STAT_IVS + 1, change);
        lowest = min(lowest, highest);
    }
    else
    {
        lowest = RngMenu_Cycle(lowest, MAX_PER_STAT_IVS + 1, change);
        highest = max(lowest, highest);
    }
    sFilter.minIvs[iv] = lowest;
    sExtra.maxIvCuts[iv] = MAX_PER_STAT_IVS - highest;
}

static void ChangeHiddenPower(s32 change)
{
    if (JOY_HELD(R_BUTTON))
    {
        sExtra.minHiddenPower = RngMenu_Cycle(sExtra.minHiddenPower, MAX_HIDDEN_POWER - MIN_HIDDEN_POWER + 1, change);
        return;
    }

    // Normal stands for any type
    sExtra.hiddenPowerType = RngMenu_Cycle(sExtra.hiddenPowerType, NUMBER_OF_MON_TYPES, change);
    if (sExtra.hiddenPowerType == TYPE_MYSTERY)
        sExtra.hiddenPowerType += change;
}

static void ChangeIvSum(s32 change)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();

    if (JOY_HELD(R_BUTTON))
        change *= 10;
    settings->minIvSum = RngMenu_Cycle(settings->minIvSum, NUM_STATS * MAX_PER_STAT_IVS + 1, change);
}

// Returns FALSE if the item works like in other searches
static bool32 ChangePlanItem(s32 change)
{
    switch (sCursor)
    {
    case ITEM_TYPE:
        RngPlan_ChangeType(change);
        break;
    case ITEM_SPECIES:
        if (sFilter.type != RNG_TYPE_STATIC)
            return FALSE;
        // Fall through, because each one has its own place
    case ITEM_PLACE:
        RngPlan_ChangePlace(change);
        break;
    case ITEM_IV_SUM:
        ChangeIvSum(change);
        break;
    case ITEM_WITHIN:
        RngPlan_ChangeMinutes(change);
        break;
    default:
        return FALSE;
    }
    CopySettingsFromPlan();
    sStatus = RNG_SEARCH_OK;
    PlaySE(SE_SELECT);
    DrawFilters();
    return TRUE;
}

static void ChangeItem(s32 change)
{
    if (!IsItemEnabled(sCursor))
        return;
    if (sIsPlan && ChangePlanItem(change))
        return;

    switch (sCursor)
    {
    case ITEM_TYPE:
        sFilter.type = RngMenu_Cycle(sFilter.type, RNG_TYPE_COUNT, change);
        sFilter.species = (sFilter.type == RNG_TYPE_STARTER) ? GetStarterPokemon(0) : SPECIES_NONE;
        break;
    case ITEM_SPECIES:
        ChangeSpecies(change);
        break;
    case ITEM_SPECIAL:
        sFilter.special = RngMenu_Cycle(sFilter.special, RNG_SPECIAL_COUNT, change);
        break;
    case ITEM_GENDER:
        sExtra.gender = RngMenu_Cycle(sExtra.gender, RNG_GENDER_COUNT, change);
        break;
    case ITEM_ABILITY:
        sExtra.ability = RngMenu_Cycle(sExtra.ability, 3, change);
        break;
    case ITEM_HIDDEN_POWER:
        ChangeHiddenPower(change);
        break;
    case ITEM_NATURE:
        sFilter.nature = RngMenu_Cycle(sFilter.nature, NUM_NATURES + 1, change);
        break;
    case ITEM_FROM:
        sFilter.fromReset ^= TRUE;
        break;
    case ITEM_SEARCH:
        return;
    case ITEM_TARGET:
        RngTimer_ChangeShift(change);
        break;
    default:
        ChangeIvs(sCursor - ITEM_FIRST_IV, change);
        break;
    }
    if (sIsPlan)
        CopySettingsToPlan();
    else
        StoreSettings();
    sStatus = RNG_SEARCH_OK;
    PlaySE(SE_SELECT);
    DrawFilters();
}

static void MoveCursor(s32 change)
{
    u32 previous = sCursor;

    if (sIsPlan)
        sCursor = sPlanItems[RngMenu_Cycle(GetItemRow(sCursor) - RNG_MENU_ROW_FIRST_ITEM, ITEM_COUNT, change)];
    else
        sCursor = RngMenu_Cycle(sCursor, ITEM_COUNT, change);
    PlaySE(SE_SELECT);
    DrawItem(previous);
    DrawItem(sCursor);
    DrawInfo();
    RngMenu_CopyRows(RNG_MENU_ROW_FIRST_ITEM, ITEM_COUNT);
    RngMenu_CopyRows(RNG_MENU_ROW_INFO, 1);
}

static void StartExit(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_Exit;
}

static void StartEditingFrame(u8 taskId)
{
    // An Egg isn't decided by the frame alone, so the target has to know what to look for
    if (sFilter.type == RNG_TYPE_EGG)
    {
        PlaySE(SE_FAILURE);
        sStatus = STATUS_NO_FRAME;
        DrawFilters();
        return;
    }

    PlaySE(SE_SELECT);
    sStatus = RNG_SEARCH_OK;
    sIsEditingFrame = TRUE;
    sFrameDigit = RNG_ADVANCE_FIRST_DIGIT;
    sFrame = gPokemonStoragePtr->rngTarget.active ? gPokemonStoragePtr->rngTarget.advances : RngHud_GetAdvances();
    DrawFilters();
    gTasks[taskId].func = Task_EditFrame;
}

static void Task_EditFrame(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(JOY_NEW(A_BUTTON) ? SE_SUCCESS : SE_SELECT);
        if (JOY_NEW(A_BUTTON))
            RngHud_SetTarget(sFilter.type, sFrame, sFilter.fromReset && RngSearch_TypeCanStartFromReset(sFilter.type));
        sIsEditingFrame = FALSE;
        RngMenu_ReturnToFilters(taskId);
    }
    else if (JOY_REPEAT(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        if (gMain.newAndRepeatedKeys & DPAD_LEFT)
            sFrameDigit = RngMenu_Cycle(sFrameDigit, RNG_ADVANCE_DIGITS, -1);
        else if (gMain.newAndRepeatedKeys & DPAD_RIGHT)
            sFrameDigit = RngMenu_Cycle(sFrameDigit, RNG_ADVANCE_DIGITS, 1);
        else
            sFrame = RngMenu_ChangeDigit(sFrame, 10, sFrameDigit, RNG_ADVANCE_DIGITS, RNG_ADVANCE_MAX, (gMain.newAndRepeatedKeys & DPAD_UP) ? 1 : -1);
        DrawItem(ITEM_TARGET);
        RngMenu_CopyRows(RNG_MENU_ROW_FIRST_ITEM + ITEM_TARGET, 1);
    }
    else
    {
        DrawStatusRow();
    }
}

static void Task_Filters(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        StartExit(taskId);
    }
    else if (JOY_HELD(L_BUTTON) && JOY_HELD(R_BUTTON) && JOY_NEW(L_BUTTON | R_BUTTON))
    {
        ResetSettings();
    }
    else if (JOY_NEW(START_BUTTON) && !sIsPlan)
    {
        PlaySE(SE_SELECT);
        sStatus = RNG_SEARCH_OK;
        RngTools_OpenPage(taskId);
    }
    else if (JOY_NEW(START_BUTTON))
    {
        PlaySE(SE_SELECT);
        sStatus = RNG_SEARCH_OK;
        RngSeeds_OpenPage(taskId);
    }
    else if (JOY_NEW(A_BUTTON) && sCursor == ITEM_TARGET)
    {
        StartEditingFrame(taskId);
    }
    else if (JOY_NEW(SELECT_BUTTON) && sCursor == ITEM_TARGET)
    {
        PlaySE(SE_SELECT);
        RngHud_ClearTarget();
        RngList_StopAutomatic();
        DrawFilters();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        sStatus = sIsPlan ? RngPlan_Start() : RngSearch_Start(&sFilter, &sExtra);
        if (sStatus != RNG_SEARCH_OK)
        {
            PlaySE(SE_FAILURE);
            DrawFilters();
            return;
        }
        PlaySE(SE_SELECT);
        sResultCursor = 0;
        sSearchTimer = 0;
        DrawResultPage();
        gTasks[taskId].func = sIsPlan ? Task_PlanResults : Task_Results;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        MoveCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        MoveCursor(1);
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        ChangeItem(-1);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        ChangeItem(1);
    }
    else
    {
        DrawStatusRow();
    }
}

void RngMenu_ReturnToFilters(u8 taskId)
{
    DrawFilters();
    gTasks[taskId].func = Task_Filters;
}

static void AddResultToList(void)
{
    const struct RngResult *result = RngSearch_GetResult(sResultCursor);
    struct RngListedTarget target;
    const u8 *text = sText_Listed;

    target.advances = result->advances;
    target.seed = (sFilter.fromReset && RngSearch_TypeCanStartFromReset(sFilter.type)) ? RngId_GetStartSeed() : gRngSeed;
    target.species = result->species;
    target.type = sFilter.type;
    target.nature = GetNatureFromPersonality(result->personality);
    target.isShiny = result->isShiny;
    target.mapGroup = gSaveBlock1Ptr->location.mapGroup;
    target.mapNum = gSaveBlock1Ptr->location.mapNum;

    if (sFilter.type == RNG_TYPE_EGG) // The target would have to be searched again all the time
        text = sText_NotListed;
    else if (!RngList_Add(&target))
        text = sText_ListFull;
    PlaySE((text == sText_Listed) ? SE_SUCCESS : SE_FAILURE);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, text, RNG_MENU_COLOR_SELECTED);
    RngMenu_CopyRows(RNG_MENU_ROW_HELP, 1);
}

static void Task_Results(u8 taskId)
{
    u32 count = RngSearch_GetResultCount();
    u32 i;
    bool32 searching;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawFilters();
        gTasks[taskId].func = Task_Filters;
        return;
    }
    if (JOY_NEW(A_BUTTON) && count != 0)
    {
        PlaySE(SE_SUCCESS);
        RngHud_SetTarget(sFilter.type, RngSearch_GetResult(sResultCursor)->advances,
                         sFilter.fromReset && RngSearch_TypeCanStartFromReset(sFilter.type));
        StartExit(taskId);
        return;
    }
    if (JOY_NEW(SELECT_BUTTON) && count != 0)
    {
        AddResultToList();
        return;
    }
    if (JOY_NEW(R_BUTTON) && count == RNG_SEARCH_MAX_RESULTS)
    {
        PlaySE(SE_SELECT);
        RngSearch_ClearResults();
        sResultCursor = 0;
        DrawResultPage();
        return;
    }
    if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && count > 1)
    {
        u32 previous = sResultCursor;

        PlaySE(SE_SELECT);
        sResultCursor = RngMenu_Cycle(sResultCursor, count, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawResult(previous);
        DrawResult(sResultCursor);
        return;
    }

    UpdateTimes();
    if (count == RNG_SEARCH_MAX_RESULTS)
        return;

    searching = RngSearch_Run();
    for (i = count; i < RngSearch_GetResultCount(); i++)
        DrawResult(i);
    if (sSearchTimer++ % 8 == 0 || !searching)
    {
        RngMenu_DrawProgress(searching, RngSearch_GetProgress(), RngSearch_TypeHasIvs(sFilter.type) ? PROGRESS_COLUMN : 0);
        DrawStatNames();
        RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
    }
    if (!searching && RngSearch_GetResultCount() == 0)
        RngMenu_DrawNothingFound();
}

static void DrawPlanPage(void)
{
    u32 i;

    DrawResultPage();
    for (i = 0; i < GetShownResultCount(); i++)
        DrawResult(i);
}

static void Task_PlanBrowse(u8 taskId)
{
    u32 count = RngPlan_GetResultCount();

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (RngPlan_IsGroupOpen())
        {
            RngPlan_CloseGroup();
            sResultCursor = sGroupCursor;
            DrawPlanPage();
            return;
        }
        RngPlan_Stop();
        RngMenu_ReturnToFilters(taskId);
    }
    else if (count == 0)
    {
        return;
    }
    else if (JOY_NEW(A_BUTTON) && !RngPlan_IsGroupOpen())
    {
        PlaySE(SE_SELECT);
        RngPlan_OpenGroup(sResultCursor);
        sGroupCursor = sResultCursor;
        sResultCursor = 0;
        DrawPlanPage();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SUCCESS);
        RngPlan_Choose(sResultCursor);
        RngPlan_Stop();
        RngIdMenu_SelectSearch();
        StartExit(taskId);
    }
    else if (JOY_NEW(SELECT_BUTTON) && !RngPlan_IsGroupOpen())
    {
        PlaySE(SE_SELECT);
        RngPlan_ChangeSort();
        sResultCursor = 0;
        DrawPlanPage();
    }
    else if (JOY_REPEAT(L_BUTTON | R_BUTTON | DPAD_LEFT | DPAD_RIGHT) && RngPlan_GetPageCount() > 1)
    {
        PlaySE(SE_SELECT);
        RngPlan_ChangePage((gMain.newAndRepeatedKeys & (L_BUTTON | DPAD_LEFT)) ? -1 : 1);
        sResultCursor = 0;
        DrawPlanPage();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && count > 1)
    {
        u32 previous = sResultCursor;

        PlaySE(SE_SELECT);
        sResultCursor = RngMenu_Cycle(sResultCursor, count, (gMain.newAndRepeatedKeys & DPAD_UP) ? -1 : 1);
        DrawResult(previous);
        DrawResult(sResultCursor);
    }
}

static void Task_PlanResults(u8 taskId)
{
    bool32 searching;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RngPlan_Stop();
        RngMenu_ReturnToFilters(taskId);
        return;
    }

    searching = RngPlan_Run();
    if (sSearchTimer++ % 8 == 0 || !searching)
    {
        RngMenu_DrawProgress(searching, RngSearch_GetProgress(), PROGRESS_COLUMN);
        RngMenu_CopyRows(RNG_MENU_ROW_STATUS, 1);
    }
    if (!searching)
    {
        DrawPlanPage();
        if (RngPlan_GetResultCount() == 0)
            RngMenu_DrawNothingFound();
        gTasks[taskId].func = Task_PlanBrowse;
    }
}

static void Task_Exit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(sIsPlan ? CB2_InitRngIdMenu : CB2_ReturnToField);
    }
}
