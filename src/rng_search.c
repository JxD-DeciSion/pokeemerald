#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "main.h"
#include "overworld.h"
#include "pokeblock.h"
#include "pokemon.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_search.h"
#include "safari_zone.h"
#include "time_events.h"
#include "wild_encounter.h"
#include "constants/abilities.h"
#include "constants/daycare.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"

// Advances to skip at the start (20 seconds), to get to the Pokémon or back into the game
#define MIN_WAIT 1200

#define STARTER_LEVEL 5 // See CB2_GiveStarter

#define RNG_MULT          1103515245
#define RNG_ADD           24691
#define RNG_MULT_INVERSE  0xEEB9EB65

#define NEXT(state)       ((state) * RNG_MULT + RNG_ADD)
#define PREVIOUS(state)   (((state) - RNG_ADD) * RNG_MULT_INVERSE)

// The numbers that a wild Pokémon always takes before its personality: for the slot, the level and the nature.
// A Feebas on its spot has a roll for that instead of one for the slot.
#define MIN_WILD_STEPS 3

// Each pair of natures is swapped or not, see PickWildMonNature
#define POKEBLOCK_STEPS (NUM_NATURES * (NUM_NATURES - 1) / 2)

// How many advances to calculate before checking how much of the frame is left.
// An Egg with an Everstone or a Pokéblock can take many rolls for each one.
#define ADVANCES_PER_CHECK      16
#define ADVANCES_PER_CHECK_SLOW 1

// Lines on which the search has to stop so that the frame can still be finished in time
#define SEARCH_END_LINE   125
#define SEARCH_LAST_LINE  159

// What decides an Egg besides the RNG
struct RngEggParents
{
    u8 chance;
    u8 nature;                             // For Everstone, or NUM_NATURES
    u8 ivs[DAYCARE_MON_COUNT][NUM_STATS];  // In the order used by the game
};

struct RngSearch
{
    struct RngFilter filter;
    struct RngResult results[RNG_SEARCH_MAX_RESULTS];
    u8 resultCount;
    u8 foundHere;                       // Results that belong to the current advance
    u8 shownHere;                       // How many of those were already on earlier pages
    bool8 isPageFull;                   // More results than fit
    struct RngFilterExtra extra;
    u8 leadNature;                      // For Synchronize, or NUM_NATURES
    bool8 hasTypeLead;                  // Magnet Pull or Static
    u8 typeSlotCount;                   // For those
    u8 typeSlots[NUM_LAND_MONS_ENCOUNTER_SLOTS];
    bool8 hasLevelLead;                 // Hustle, Vital Spirit or Pressure
    u8 weakLevel;                       // Up to this level, Keen Eye or Intimidate can prevent an encounter
    u8 charmGender;                     // That Cute Charm attracts, or MON_GENDERLESS without it
    u8 minCharmRatio;                   // Of the Pokémon that it works on
    u8 maxCharmRatio;
    bool8 isSafari;
    bool8 hasPokeblock;
    bool8 hasNatureGain;                // Whether any nature likes the Pokéblock
    bool8 natureGains[NUM_NATURES];     // Which ones do
    bool8 isRoute119;                   // Every rod first rolls for Feebas there
    bool8 isFeebasSpot;
    u16 encounterRate;                  // For Rock Smash, or 0 if there always is an encounter
    u8 maxSteps;                        // Before the personality, without those for a Pokéblock
    u16 mirageNumber;
    u16 eggSpecies[2];                  // Without and with the bit for a male one
    u32 pokeblockMult;                  // To go back by POKEBLOCK_STEPS
    u32 pokeblockAdd;
    u16 shinyId;
    u32 state;                          // RNG state after 'advances' advances
    u32 advances;
    u32 firstAdvance;
    u32 eggDifference;                  // Between advances and the VBlank counter
    bool8 isPlan;
    u8 place;
    u16 planSeed;
    u8 minIvSum;
    const struct WildPokemon *wildMons; // First of the current type
    struct RngEggParents parents;
};

static EWRAM_DATA struct RngSearch sSearch = {0};

// Gifts and Pokémon that are met in a fixed place
static const struct RngStaticMon sStaticMons[] =
{
    {MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, SPECIES_CHIKORITA, 5},
    {MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, SPECIES_CYNDAQUIL, 5},
    {MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, SPECIES_TOTODILE, 5},
    {MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, SPECIES_LATIAS, 40}, // When answering the question about the TV
    {MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, SPECIES_LATIOS, 40},
    {MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, SPECIES_LATIAS, 40},
    {MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, SPECIES_LATIOS, 40},
    {MAP_RUSTBORO_CITY_DEVON_CORP_2F, SPECIES_LILEEP, 20},
    {MAP_RUSTBORO_CITY_DEVON_CORP_2F, SPECIES_ANORITH, 20},
    {MAP_MOSSDEEP_CITY_STEVENS_HOUSE, SPECIES_BELDUM, 5},
    {MAP_ROUTE119_WEATHER_INSTITUTE_2F, SPECIES_CASTFORM, 25},
    {MAP_FORTREE_CITY, SPECIES_KECLEON, 30},
    {MAP_ROUTE119, SPECIES_KECLEON, 30},
    {MAP_ROUTE120, SPECIES_KECLEON, 30},
    {MAP_NEW_MAUVILLE_INSIDE, SPECIES_VOLTORB, 25},
    {MAP_AQUA_HIDEOUT_B1F, SPECIES_ELECTRODE, 30},
    {MAP_BATTLE_FRONTIER_OUTSIDE_EAST, SPECIES_SUDOWOODO, 40},
    {MAP_DESERT_RUINS, SPECIES_REGIROCK, 40},
    {MAP_ISLAND_CAVE, SPECIES_REGICE, 40},
    {MAP_ANCIENT_TOMB, SPECIES_REGISTEEL, 40},
    {MAP_MARINE_CAVE_END, SPECIES_KYOGRE, 70},
    {MAP_TERRA_CAVE_END, SPECIES_GROUDON, 70},
    {MAP_SKY_PILLAR_TOP, SPECIES_RAYQUAZA, 70},
    {MAP_SOUTHERN_ISLAND_INTERIOR, SPECIES_LATIAS, 50},
    {MAP_SOUTHERN_ISLAND_INTERIOR, SPECIES_LATIOS, 50},
    {MAP_NAVEL_ROCK_TOP, SPECIES_HO_OH, 70},
    {MAP_NAVEL_ROCK_BOTTOM, SPECIES_LUGIA, 70},
    {MAP_BIRTH_ISLAND_EXTERIOR, SPECIES_DEOXYS, 30},
    {MAP_FARAWAY_ISLAND_INTERIOR, SPECIES_MEW, 30},
};

const u8 gRngIvOrder[NUM_STATS] =
{
    MON_DATA_HP_IV,
    MON_DATA_ATK_IV,
    MON_DATA_DEF_IV,
    MON_DATA_SPATK_IV,
    MON_DATA_SPDEF_IV,
    MON_DATA_SPEED_IV,
};

// Position in gRngIvOrder of each stat in the order used by the game
static const u8 sIvPositions[NUM_STATS] =
{
    [STAT_HP] = 0,
    [STAT_ATK] = 1,
    [STAT_DEF] = 2,
    [STAT_SPEED] = 5,
    [STAT_SPATK] = 3,
    [STAT_SPDEF] = 4,
};

// Same as personality % NUM_NATURES, which is too slow for this many numbers
static inline u32 GetNatureFromRolls(u32 low, u32 high)
{
    u32 value = high * 11 + low;             // 65536 % 25 = 11

    value = (value >> 10) * 24 + (value & 1023); // 1024 % 25 = 24
    return value - ((value * 5243) >> 17) * NUM_NATURES;
}

bool32 RngSearch_TypeHasSpecies(u32 type)
{
    return RngSearch_IsTypeWild(type) || type == RNG_TYPE_STARTER || type == RNG_TYPE_STATIC;
}

bool32 RngSearch_IsTypeWild(u32 type)
{
    return type >= RNG_TYPE_GRASS && type <= RNG_TYPE_ROCK_SMASH;
}

bool32 RngSearch_TypeHasPersonality(u32 type)
{
    return type != RNG_TYPE_EGG_IVS;
}

bool32 RngSearch_TypeHasIvs(u32 type)
{
    return type != RNG_TYPE_EGG;
}

bool32 RngSearch_TypeCanStartFromReset(u32 type)
{
    // This Egg also depends on how the advances and the VBlank counter differ, which isn't known in advance.
    // Neither is the next seed from the clock.
    return type != RNG_TYPE_EGG && !RngId_IsClockMode();
}

// Otherwise there is no telling which gender and ability a personality gives
static bool32 IsSpeciesKnown(const struct RngFilter *filter)
{
    switch (filter->type)
    {
    case RNG_TYPE_STATIC:
        return filter->species != SPECIES_NONE;
    case RNG_TYPE_EGG_IVS:
        return FALSE;
    default:
        return TRUE;
    }
}

static bool32 HasFixedGender(u32 ratio)
{
    return ratio == MON_MALE || ratio == MON_FEMALE || ratio == MON_GENDERLESS;
}

bool32 RngSearch_CanFilterGender(const struct RngFilter *filter)
{
    return IsSpeciesKnown(filter)
        && (filter->species == SPECIES_NONE || !HasFixedGender(gSpeciesInfo[filter->species].genderRatio));
}

bool32 RngSearch_CanFilterAbility(const struct RngFilter *filter)
{
    return IsSpeciesKnown(filter)
        && (filter->species == SPECIES_NONE || gSpeciesInfo[filter->species].abilities[1] != ABILITY_NONE);
}

static const struct RngStaticMon *GetStaticMon(u32 index)
{
    u32 map = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStaticMons); i++)
    {
        if (sStaticMons[i].map == map && index-- == 0)
            return &sStaticMons[i];
    }
    return NULL;
}

const struct RngStaticMon *RngSearch_GetStaticEntry(u32 index)
{
    return (index < ARRAY_COUNT(sStaticMons)) ? &sStaticMons[index] : NULL;
}

u16 RngSearch_GetStaticSpecies(u32 index)
{
    const struct RngStaticMon *mon = GetStaticMon(index);

    return (mon != NULL) ? mon->species : SPECIES_NONE;
}

static u32 GetStaticLevel(u32 species)
{
    const struct RngStaticMon *mon;
    u32 i;

    if (sSearch.isPlan)
        return sStaticMons[sSearch.place].level;

    for (i = 0; (mon = GetStaticMon(i)) != NULL; i++)
    {
        if (mon->species == species)
            return mon->level;
    }
    return 0;
}

static void AddCharmRatio(u32 species)
{
    u32 ratio = gSpeciesInfo[species].genderRatio;

    if (HasFixedGender(ratio))
        return;
    sSearch.minCharmRatio = min(sSearch.minCharmRatio, ratio);
    sSearch.maxCharmRatio = max(sSearch.maxCharmRatio, ratio);
}

static void PrepareCuteCharm(void)
{
    u32 first, count, i;

    sSearch.minCharmRatio = 0xFF;
    sSearch.maxCharmRatio = 0;
    GetWildMonSlots(sSearch.filter.type, &first, &count);
    for (i = first; i < first + count; i++)
        AddCharmRatio(sSearch.wildMons[i].species);
    if (sSearch.isFeebasSpot)
        AddCharmRatio(gWildFeebas.species);

    // The game doesn't roll for it if it can't have an effect
    if (sSearch.maxCharmRatio == 0)
        return;

    sSearch.charmGender = (GetMonGender(&gPlayerParty[0]) == MON_FEMALE) ? MON_MALE : MON_FEMALE;
    sSearch.maxSteps++;
}

static void PrepareLead(void)
{
    u32 type = sSearch.filter.type;
    u32 ability, level;

    if (GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
        return;

    ability = GetMonAbility(&gPlayerParty[0]);
    switch (ability)
    {
    case ABILITY_SYNCHRONIZE:
        sSearch.leadNature = GetNatureFromPersonality(GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY));
        sSearch.maxSteps++;
        break;
    case ABILITY_CUTE_CHARM:
        PrepareCuteCharm();
        break;
    case ABILITY_MAGNET_PULL:
    case ABILITY_STATIC:
        if (type == RNG_TYPE_GRASS || (type == RNG_TYPE_SURF && ability == ABILITY_STATIC))
        {
            sSearch.hasTypeLead = TRUE;
            sSearch.typeSlotCount = GetWildMonSlotsForAbility(sSearch.wildMons, type, ability, sSearch.typeSlots);
            sSearch.maxSteps++;
        }
        break;
    case ABILITY_HUSTLE:
    case ABILITY_VITAL_SPIRIT:
    case ABILITY_PRESSURE:
        sSearch.hasLevelLead = TRUE;
        sSearch.maxSteps++;
        break;
    case ABILITY_KEEN_EYE:
    case ABILITY_INTIMIDATE:
        // They make no difference to Sweet Scent, which is how to hit a target in grass or on water
        level = GetMonData(&gPlayerParty[0], MON_DATA_LEVEL);
        if (type == RNG_TYPE_ROCK_SMASH && level > 5)
        {
            sSearch.weakLevel = level - 5;
            sSearch.maxSteps++;
        }
        break;
    }
}

static void PrepareSafari(void)
{
    u16 result = gSpecialVar_Result;
    struct Pokeblock *pokeblock;
    u32 i;

    if (!GetSafariZoneFlag())
        return;

    sSearch.isSafari = TRUE;
    sSearch.maxSteps++;

    pokeblock = SafariZoneGetActivePokeblock();
    gSpecialVar_Result = result; // Was changed by that
    if (pokeblock == NULL)
        return;

    sSearch.hasPokeblock = TRUE;
    for (i = 0; i < NUM_NATURES; i++)
    {
        sSearch.natureGains[i] = PokeblockGetGain(i, pokeblock) > 0;
        sSearch.hasNatureGain |= sSearch.natureGains[i];
    }

    sSearch.pokeblockMult = 1;
    sSearch.pokeblockAdd = 0;
    for (i = 0; i < POKEBLOCK_STEPS; i++)
    {
        sSearch.pokeblockMult *= RNG_MULT_INVERSE;
        sSearch.pokeblockAdd = PREVIOUS(sSearch.pokeblockAdd);
    }
}

// Without a lead or a Pokéblock, because there is no party yet
static void PreparePlannedWild(void)
{
    const struct WildPokemonHeader *header = &gWildMonHeaders[sSearch.place];
    u32 type = sSearch.filter.type;

    if (type >= RNG_TYPE_OLD_ROD && type <= RNG_TYPE_SUPER_ROD
     && header->mapGroup == MAP_GROUP(MAP_ROUTE119) && header->mapNum == MAP_NUM(MAP_ROUTE119))
    {
        sSearch.isRoute119 = TRUE;
        sSearch.isFeebasSpot = sSearch.filter.species == gWildFeebas.species;
        sSearch.maxSteps++;
    }
    if (Overworld_GetMapHeaderByGroupAndId(header->mapGroup, header->mapNum)->regionMapSectionId == MAPSEC_SAFARI_ZONE)
    {
        sSearch.isSafari = TRUE;
        sSearch.maxSteps++;
    }
}

static u32 PrepareWild(void)
{
    u32 type = sSearch.filter.type;

    sSearch.wildMons = sSearch.isPlan ? GetHeaderWildMons(sSearch.place, type) : GetCurrentMapWildMons(type);
    if (sSearch.wildMons == NULL)
        return RNG_SEARCH_NO_MONS;

    sSearch.leadNature = NUM_NATURES;
    sSearch.hasTypeLead = FALSE;
    sSearch.typeSlotCount = 0;
    sSearch.hasLevelLead = FALSE;
    sSearch.weakLevel = 0;
    sSearch.charmGender = MON_GENDERLESS;
    sSearch.isSafari = FALSE;
    sSearch.hasPokeblock = FALSE;
    sSearch.hasNatureGain = FALSE;
    sSearch.isRoute119 = FALSE;
    sSearch.isFeebasSpot = FALSE;
    sSearch.encounterRate = 0;
    if (type == RNG_TYPE_ROCK_SMASH)
        sSearch.encounterRate = GetRockSmashEncounterRate(sSearch.isPlan ? sSearch.place : GetCurrentMapWildMonHeaderId(), sSearch.isPlan);
    sSearch.maxSteps = MIN_WILD_STEPS;
    if (sSearch.isPlan)
    {
        PreparePlannedWild();
        return RNG_SEARCH_OK;
    }
    if (type >= RNG_TYPE_OLD_ROD && type <= RNG_TYPE_SUPER_ROD && IsOnRoute119())
    {
        sSearch.isRoute119 = TRUE;
        sSearch.isFeebasSpot = IsFacingFeebasSpot();
        sSearch.maxSteps++;
        if (sSearch.filter.species == gWildFeebas.species && !sSearch.isFeebasSpot)
            return RNG_SEARCH_NO_FEEBAS;
    }

    PrepareLead();
    PrepareSafari();
    return RNG_SEARCH_OK;
}

static void GetEggParents(struct RngEggParents *parents)
{
    s32 nature = GetDaycareEverstoneNature();
    u32 i, j;

    parents->chance = GetDaycareEggChance();
    parents->nature = (nature < 0) ? NUM_NATURES : nature;
    for (i = 0; i < DAYCARE_MON_COUNT; i++)
    {
        for (j = 0; j < NUM_STATS; j++)
            parents->ivs[i][j] = GetBoxMonData(&gSaveBlock1Ptr->daycare.mons[i].mon, MON_DATA_HP_IV + j);
    }
}

static u32 PrepareEgg(void)
{
    if (gSaveBlock1Ptr->daycare.offspringPersonality != 0)
        return RNG_SEARCH_EGG_WAITING;

    GetEggParents(&sSearch.parents);
    if (sSearch.parents.chance == 0)
        return RNG_SEARCH_NO_EGG_POSSIBLE;

    sSearch.eggSpecies[0] = GetDaycareEggSpecies(0);
    sSearch.eggSpecies[1] = GetDaycareEggSpecies(EGG_GENDER_MALE);
    sSearch.eggDifference = RngHud_GetEggDifference();
    return RNG_SEARCH_OK;
}

static u32 PrepareEggIvs(void)
{
    if (gSaveBlock1Ptr->daycare.offspringPersonality == 0)
        return RNG_SEARCH_NO_EGG_WAITING;

    GetEggParents(&sSearch.parents);
    return RNG_SEARCH_OK;
}

static u32 StartSearch(const struct RngFilter *filter, const struct RngFilterExtra *extra)
{
    u32 status = RNG_SEARCH_OK;

    sSearch.filter = *filter;
    sSearch.extra = *extra;
    if (!RngSearch_CanFilterGender(filter))
        sSearch.extra.gender = RNG_GENDER_ANY;
    if (!RngSearch_CanFilterAbility(filter))
        sSearch.extra.ability = 0;
    sSearch.mirageNumber = GetMirageIslandNumber();
    sSearch.resultCount = 0;
    sSearch.foundHere = 0;
    sSearch.shownHere = 0;
    sSearch.isPageFull = FALSE;
    sSearch.shinyId = RngId_GetTid() ^ RngId_GetSid();

    if (filter->type == RNG_TYPE_STARTER)
    {
        if (!sSearch.isPlan && FlagGet(FLAG_SYS_POKEMON_GET))
            status = RNG_SEARCH_HAS_STARTER;
    }
    else if (RngSearch_IsTypeWild(filter->type))
    {
        status = PrepareWild();
    }
    else if (filter->type == RNG_TYPE_EGG)
    {
        status = PrepareEgg();
    }
    else if (filter->type == RNG_TYPE_EGG_IVS)
    {
        status = PrepareEggIvs();
    }
    if (status != RNG_SEARCH_OK)
        return status;

    if (sSearch.isPlan || (filter->fromReset && RngSearch_TypeCanStartFromReset(filter->type)))
    {
        sSearch.state = sSearch.isPlan ? sSearch.planSeed : RngId_GetStartSeed();
        sSearch.advances = 0;
        sSearch.firstAdvance = MIN_WAIT;
        if (!sSearch.isPlan)
            sSearch.firstAdvance += RngHud_GetOffset();
    }
    else
    {
        sSearch.state = gRngValue;
        sSearch.advances = RngHud_GetAdvances();
        sSearch.firstAdvance = sSearch.advances + MIN_WAIT + RngHud_GetDelay(filter->type);
    }
    sSearch.state = RngHud_AdvancesToState(sSearch.state, sSearch.firstAdvance - sSearch.advances);
    sSearch.advances = sSearch.firstAdvance;
    return RNG_SEARCH_OK;
}

u32 RngSearch_Start(const struct RngFilter *filter, const struct RngFilterExtra *extra)
{
    sSearch.isPlan = FALSE;
    sSearch.minIvSum = 0;
    return StartSearch(filter, extra);
}

u32 RngSearch_StartPlan(const struct RngFilter *filter, const struct RngFilterExtra *extra, u32 place, u32 minIvSum, u32 seed)
{
    sSearch.isPlan = TRUE;
    sSearch.place = place;
    sSearch.minIvSum = minIvSum;
    sSearch.planSeed = seed;
    return StartSearch(filter, extra);
}

void RngSearch_SetMinIvSum(u32 minIvSum)
{
    sSearch.minIvSum = minIvSum;
}

u32 RngSearch_Restart(void)
{
    struct RngFilter filter = sSearch.filter;
    struct RngFilterExtra extra = sSearch.extra;

    return RngSearch_Start(&filter, &extra);
}

const struct RngFilter *RngSearch_GetFilter(void)
{
    return &sSearch.filter;
}

void RngSearch_ClearResults(void)
{
    sSearch.resultCount = 0;
    sSearch.isPageFull = FALSE;
}

u32 RngSearch_GetProgress(void)
{
    return sSearch.advances;
}

u32 RngSearch_GetResultCount(void)
{
    return sSearch.resultCount;
}

const struct RngResult *RngSearch_GetResult(u32 index)
{
    return &sSearch.results[index];
}

// See Cmd_hiddenpowercalc
u32 RngSearch_GetHiddenPower(const u8 *ivs, u32 *type)
{
    u32 typeBits = 0;
    u32 powerBits = 0;
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u32 iv = ivs[sIvPositions[i]];

        typeBits |= (iv & 1) << i;
        powerBits |= ((iv >> 1) & 1) << i;
    }
    // All but Normal and the unused one
    *type = (NUMBER_OF_MON_TYPES - 3) * typeBits / 63 + 1;
    if (*type >= TYPE_MYSTERY)
        (*type)++;
    return 40 * powerBits / 63 + MIN_HIDDEN_POWER;
}

static bool32 AreIvsWanted(const u8 *ivs)
{
    const struct RngFilterExtra *extra = &sSearch.extra;
    u32 type, power, i;

    if (ivs[0] + ivs[1] + ivs[2] + ivs[3] + ivs[4] + ivs[5] < sSearch.minIvSum)
        return FALSE;

    for (i = 0; i < NUM_STATS; i++)
    {
        if (ivs[i] < sSearch.filter.minIvs[i] || ivs[i] > MAX_PER_STAT_IVS - extra->maxIvCuts[i])
            return FALSE;
    }

    if (extra->hiddenPowerType == TYPE_NORMAL && extra->minHiddenPower == 0)
        return TRUE;
    power = RngSearch_GetHiddenPower(ivs, &type);
    return (extra->hiddenPowerType == TYPE_NORMAL || extra->hiddenPowerType == type)
        && power >= MIN_HIDDEN_POWER + extra->minHiddenPower;
}

static inline bool32 IsPersonalitySpecial(u32 low, u32 high)
{
    switch (sSearch.filter.special)
    {
    case RNG_SPECIAL_SHINY:
        return (low ^ high ^ sSearch.shinyId) < SHINY_ODDS;
    case RNG_SPECIAL_MIRAGE:
        return low == sSearch.mirageNumber;
    default:
        return TRUE;
    }
}

static bool32 IsGenderAndAbilityWanted(u32 species, u32 personality)
{
    const struct RngFilterExtra *extra = &sSearch.extra;

    if (extra->ability != 0)
    {
        bool32 isSecond = gSpeciesInfo[species].abilities[1] != ABILITY_NONE && (personality & 1);

        if (isSecond != (extra->ability == 2))
            return FALSE;
    }
    if (extra->gender != RNG_GENDER_ANY)
    {
        u32 wanted = (extra->gender == RNG_GENDER_MALE) ? MON_MALE : MON_FEMALE;

        if (GetGenderFromSpeciesAndPersonality(species, personality) != wanted)
            return FALSE;
    }
    return TRUE;
}

void RngSearch_RollsToIvs(u32 first, u32 second, u8 *ivs)
{
    ivs[0] = first & MAX_IV_MASK;          // HP
    ivs[1] = (first >> 5) & MAX_IV_MASK;   // Attack
    ivs[2] = (first >> 10) & MAX_IV_MASK;  // Defense
    ivs[3] = (second >> 5) & MAX_IV_MASK;  // Sp. Attack
    ivs[4] = (second >> 10) & MAX_IV_MASK; // Sp. Defense
    ivs[5] = second & MAX_IV_MASK;         // Speed
}

static struct RngResult *AddResult(u32 advances, u32 personality)
{
    struct RngResult *result;

    if (sSearch.foundHere < sSearch.shownHere)
    {
        sSearch.foundHere++;
        return NULL;
    }
    if (sSearch.resultCount == RNG_SEARCH_MAX_RESULTS)
    {
        sSearch.isPageFull = TRUE;
        return NULL;
    }

    sSearch.foundHere++;
    result = &sSearch.results[sSearch.resultCount++];
    memset(result, 0, sizeof(*result));
    result->advances = advances;
    result->personality = personality;
    result->isShiny = RngSearch_TypeHasPersonality(sSearch.filter.type)
                   && (HIHALF(personality) ^ LOHALF(personality) ^ sSearch.shinyId) < SHINY_ODDS;
    return result;
}

#define ROLL() (state = NEXT(state), steps--, state >> 16)

// The game would already have taken the personalities that it rolled before the current one, if they were right
struct WildBlocks
{
    bool32 natureSeen; // One of them has the same nature
    s32 lowestGender;  // The lowest byte of those, which decides the gender
    s32 highestGender;
};

// Goes through what the game does before it rolls for the personality, see TryGenerateWildMon.
// Returns TRUE if this takes exactly the given steps and leads to the personality.
static bool32 IsEncounterFor(u32 state, s32 steps, u32 personality, u32 nature, const struct WildBlocks *blocks, u32 *species, u32 *level)
{
    const struct WildPokemon *mon;
    bool32 isCharmed = FALSE;
    s32 ratio;
    u32 minLevel, maxLevel, roll;

    if (sSearch.isRoute119 && ROLL() % 100 <= 49 && sSearch.isFeebasSpot)
        mon = &gWildFeebas;
    else if (sSearch.hasTypeLead && ROLL() % 2 == 0 && sSearch.typeSlotCount != 0)
        mon = &sSearch.wildMons[sSearch.typeSlots[ROLL() % sSearch.typeSlotCount]];
    else
        mon = &sSearch.wildMons[GetWildMonIndexFromRoll(sSearch.filter.type, ROLL())];

    *species = mon->species;
    if (sSearch.filter.species != SPECIES_NONE && sSearch.filter.species != mon->species)
        return FALSE;

    minLevel = min(mon->minLevel, mon->maxLevel);
    maxLevel = max(mon->minLevel, mon->maxLevel);
    roll = ROLL() % (maxLevel - minLevel + 1);
    if (sSearch.hasLevelLead)
    {
        if (ROLL() % 2 == 0)
            roll = maxLevel - minLevel;
        else if (roll != 0)
            roll--;
    }
    *level = minLevel + roll;

    // The lead keeps it away
    if (*level <= sSearch.weakLevel && ROLL() % 2 == 0)
        return FALSE;

    ratio = gSpeciesInfo[mon->species].genderRatio;
    if (sSearch.charmGender != MON_GENDERLESS && !HasFixedGender(ratio))
        isCharmed = ROLL() % 3 != 0;

    if (!isCharmed)
    {
        if (blocks->natureSeen)
            return FALSE;
    }
    else if (GetGenderFromSpeciesAndPersonality(mon->species, personality) != sSearch.charmGender
          || (sSearch.charmGender == MON_FEMALE && blocks->lowestGender < ratio)
          || (sSearch.charmGender == MON_MALE && blocks->highestGender >= ratio))
    {
        return FALSE;
    }

    if (sSearch.isSafari && ROLL() % 100 < 80 && sSearch.hasPokeblock)
    {
        u8 natures[NUM_NATURES];
        u32 i, j;

        if (steps < POKEBLOCK_STEPS || (sSearch.hasNatureGain && steps != POKEBLOCK_STEPS))
            return FALSE;

        for (i = 0; i < NUM_NATURES; i++)
            natures[i] = i;
        for (i = 0; i < NUM_NATURES - 1; i++)
        {
            for (j = i + 1; j < NUM_NATURES; j++)
            {
                if (ROLL() & 1)
                {
                    u8 temp;
                    SWAP(natures[i], natures[j], temp);
                }
            }
        }
        for (i = 0; i < NUM_NATURES; i++)
        {
            if (sSearch.natureGains[natures[i]])
                return natures[i] == nature;
        }
    }

    if (sSearch.leadNature != NUM_NATURES && ROLL() % 2 == 0)
        return steps == 0 && sSearch.leadNature == nature;
    return ROLL() % NUM_NATURES == nature && steps == 0;
}

#undef ROLL

// 'state' and 'advances' are for the start of the encounter
static void TryAddWildResult(u32 state, u32 advances, u32 steps, u32 personality, u32 nature, const struct WildBlocks *blocks, const u8 *ivs)
{
    struct RngResult *result;
    u32 species, level;

    // The roll right before the Pokémon decides whether there is one
    if ((s32)(advances - sSearch.firstAdvance) < 0
     || (sSearch.encounterRate != 0 && !IsEncounterRollLucky(state >> 16, sSearch.encounterRate))
     || !IsEncounterFor(state, steps, personality, nature, blocks, &species, &level)
     || species >= NUM_SPECIES // Static on water can read past the end of the list
     || !IsGenderAndAbilityWanted(species, personality))
        return;

    result = AddResult(advances, personality);
    if (result != NULL)
    {
        result->species = species;
        result->level = level;
        memcpy(result->ivs, ivs, NUM_STATS);
    }
}

// The game picks a nature, and then rolls personalities until one has it, and with Cute Charm the gender too.
// 'state' is the state before the personality that was found, so go back from there and
// add every point at which an encounter would end up with this personality.
static void AddWildResults(u32 personality, u32 nature, const u8 *ivs)
{
    u32 state = sSearch.state;
    u32 advances = sSearch.advances;
    struct WildBlocks blocks = {FALSE, 0x100, -1};
    u32 start, low, high, steps;

    while (advances >= sSearch.firstAdvance + MIN_WILD_STEPS)
    {
        // 'state' is the result of the last roll before the personality, which is for the nature or Synchronize
        if ((state >> 16) % NUM_NATURES == nature || (sSearch.leadNature == nature && (state >> 16) % 2 == 0))
        {
            start = PREVIOUS(PREVIOUS(state));
            for (steps = MIN_WILD_STEPS; steps <= sSearch.maxSteps; steps++)
            {
                start = PREVIOUS(start);
                TryAddWildResult(start, advances - steps, steps, personality, nature, &blocks, ivs);
            }
        }
        // Or for the Pokéblock. If no nature likes it, it's followed by those above.
        if (sSearch.isSafari && sSearch.hasPokeblock && (sSearch.natureGains[nature] || !sSearch.hasNatureGain))
        {
            start = PREVIOUS(PREVIOUS(state * sSearch.pokeblockMult + sSearch.pokeblockAdd));
            for (steps = POKEBLOCK_STEPS + MIN_WILD_STEPS; steps <= POKEBLOCK_STEPS + sSearch.maxSteps; steps++)
            {
                start = PREVIOUS(start);
                TryAddWildResult(start, advances - steps, steps, personality, nature, &blocks, ivs);
            }
        }

        // Go back by one personality. With the right nature and gender the game would have stopped there.
        high = state >> 16;
        state = PREVIOUS(state);
        low = state >> 16;
        state = PREVIOUS(state);
        advances -= 2;
        if (GetNatureFromRolls(low, high) == nature)
        {
            s32 gender = low & 0xFF;

            blocks.natureSeen = TRUE;
            blocks.lowestGender = min(blocks.lowestGender, gender);
            blocks.highestGender = max(blocks.highestGender, gender);
            if (sSearch.charmGender == MON_GENDERLESS
             || (sSearch.charmGender == MON_FEMALE && gender < sSearch.minCharmRatio)
             || (sSearch.charmGender == MON_MALE && gender >= sSearch.maxCharmRatio))
                break;
        }
    }
}

static void SearchMon(void)
{
    const struct RngFilter *filter = &sSearch.filter;
    u32 state = NEXT(sSearch.state);
    u32 low = state >> 16;
    u32 high, first, second, nature;
    u8 ivs[NUM_STATS];

    state = NEXT(state);
    high = state >> 16;
    if (!IsPersonalitySpecial(low, high))
        return;

    nature = GetNatureFromRolls(low, high);
    if (filter->nature != 0 && nature != filter->nature - 1)
        return;

    state = NEXT(state);
    first = state >> 16;
    second = NEXT(state) >> 16;
    RngSearch_RollsToIvs(first, second, ivs);
    if (!AreIvsWanted(ivs))
        return;

    if (RngSearch_IsTypeWild(filter->type))
    {
        AddWildResults(low | (high << 16), nature, ivs);
    }
    else if (filter->species == SPECIES_NONE || IsGenderAndAbilityWanted(filter->species, low | (high << 16)))
    {
        struct RngResult *result = AddResult(sSearch.advances, low | (high << 16));

        if (result != NULL)
        {
            // The player decides this one
            result->species = filter->species;
            result->level = (filter->type == RNG_TYPE_STARTER) ? STARTER_LEVEL : GetStaticLevel(filter->species);
            memcpy(result->ivs, ivs, NUM_STATS);
        }
    }
}

// See TryProduceOrHatchEgg and _TriggerPendingDaycareEgg
// Also gives 0 for an Egg that is sure not to have the wanted nature (plus 1), if there is one.
static inline u32 RollEgg(const struct RngEggParents *parents, u32 *rngState, u32 vblankCounter, u32 wantedNature)
{
    u32 state = NEXT(*rngState);
    u32 state2 = (u16)vblankCounter;
    u32 low, high;

    if (parents->chance <= (state >> 16) * 100 / USHRT_MAX)
    {
        *rngState = state;
        return 0;
    }

    state = NEXT(state);
    if (parents->nature != NUM_NATURES && (state >> 16) < USHRT_MAX / 2)
    {
        u32 tries;

        if (wantedNature != 0 && parents->nature != wantedNature - 1)
            return 0;
        for (tries = 0; tries <= 2400; tries++)
        {
            state = NEXT(state);
            state2 = NEXT(state2);
            low = state >> 16;
            high = state2 >> 16;
            if (GetNatureFromRolls(low, high) == parents->nature && (low | high) != 0)
                break;
        }
    }
    else
    {
        if (parents->nature != NUM_NATURES)
            state = NEXT(state);
        low = (state >> 16) % 0xFFFE + 1;
        high = NEXT(state2) >> 16;
        if (wantedNature != 0 && GetNatureFromRolls(low, high) != wantedNature - 1)
            return 0;
    }
    *rngState = state;
    return low | (high << 16);
}

static void SearchEgg(void)
{
    u32 state = sSearch.state;
    u32 personality = RollEgg(&sSearch.parents, &state, sSearch.advances - sSearch.eggDifference, sSearch.filter.nature);
    struct RngResult *result;
    u32 species;

    if (personality == 0)
        return;
    if (!IsPersonalitySpecial(LOHALF(personality), HIHALF(personality)))
        return;
    species = sSearch.eggSpecies[(personality & EGG_GENDER_MALE) != 0];
    if (!IsGenderAndAbilityWanted(species, personality))
        return;
    result = AddResult(sSearch.advances, personality);
    if (result != NULL)
        result->species = species;
}

// See CreateBoxMon and InheritIVs
static void GetEggIvs(const struct RngEggParents *parents, u32 *rngState, u8 *ivs)
{
    // The stats that can still be picked for each inherited IV, including the original's
    // mistake of always removing HP and then Defense instead of the stat that was picked
    static const u8 sAvailableStats[INHERITED_IV_COUNT][NUM_STATS] =
    {
        {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, STAT_SPDEF},
        {STAT_ATK, STAT_DEF, STAT_SPEED, STAT_SPATK, STAT_SPDEF},
        {STAT_ATK, STAT_SPEED, STAT_SPATK, STAT_SPDEF},
    };
    u32 state = NEXT(*rngState);
    u32 first = state >> 16;
    u32 stats[INHERITED_IV_COUNT];
    u32 i;

    state = NEXT(state);
    RngSearch_RollsToIvs(first, state >> 16, ivs);
    for (i = 0; i < INHERITED_IV_COUNT; i++)
    {
        state = NEXT(state);
        stats[i] = sAvailableStats[i][(state >> 16) % (NUM_STATS - i)];
    }
    for (i = 0; i < INHERITED_IV_COUNT; i++)
    {
        state = NEXT(state);
        ivs[sIvPositions[stats[i]]] = parents->ivs[(state >> 16) % DAYCARE_MON_COUNT][stats[i]];
    }
    *rngState = state;
}

static void SearchEggIvs(void)
{
    u32 state = sSearch.state;
    u8 ivs[NUM_STATS];

    GetEggIvs(&sSearch.parents, &state, ivs);
    if (AreIvsWanted(ivs))
    {
        struct RngResult *result = AddResult(sSearch.advances, gSaveBlock1Ptr->daycare.offspringPersonality);

        if (result != NULL)
            memcpy(result->ivs, ivs, NUM_STATS);
    }
}

bool32 RngSearch_Run(void)
{
    u32 line;
    bool32 isSlow = sSearch.filter.type == RNG_TYPE_EGG
                 || (RngSearch_IsTypeWild(sSearch.filter.type) && sSearch.hasPokeblock);
    u32 count = isSlow ? ADVANCES_PER_CHECK_SLOW : ADVANCES_PER_CHECK;

    do
    {
        u32 i;

        for (i = 0; i < count; i++)
        {
            if (sSearch.resultCount == RNG_SEARCH_MAX_RESULTS || sSearch.advances - sSearch.firstAdvance > RNG_SEARCH_LIMIT)
                return FALSE;

            switch (sSearch.filter.type)
            {
            default:
                SearchMon();
                break;
            case RNG_TYPE_EGG:
                SearchEgg();
                break;
            case RNG_TYPE_EGG_IVS:
                SearchEggIvs();
                break;
            }
            if (sSearch.isPageFull)
            {
                // Start with the same advance on the next page
                sSearch.shownHere = sSearch.foundHere;
                sSearch.foundHere = 0;
                return FALSE;
            }

            sSearch.foundHere = 0;
            sSearch.shownHere = 0;
            sSearch.state = NEXT(sSearch.state);
            sSearch.advances++;
        }
        line = REG_VCOUNT;
    } while (line < SEARCH_END_LINE || line > SEARCH_LAST_LINE);

    return TRUE;
}
