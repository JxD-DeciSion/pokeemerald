#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "main.h"
#include "pokemon.h"
#include "random.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_search.h"
#include "safari_zone.h"
#include "wild_encounter.h"
#include "constants/abilities.h"
#include "constants/daycare.h"
#include "constants/items.h"

// Advances to skip at the start (20 seconds), to get to the Pokémon or back into the game
#define MIN_WAIT 1200

#define STARTER_LEVEL 5 // See CB2_GiveStarter

#define RNG_MULT          1103515245
#define RNG_ADD           24691
#define RNG_MULT_INVERSE  0xEEB9EB65

#define NEXT(state)       ((state) * RNG_MULT + RNG_ADD)
#define PREVIOUS(state)   (((state) - RNG_ADD) * RNG_MULT_INVERSE)

// How many advances to calculate before checking how much of the frame is left.
// An Egg with an Everstone can take many rolls for each one.
#define ADVANCES_PER_CHECK     16
#define ADVANCES_PER_CHECK_EGG 1

// Lines on which the search has to stop so that the frame can still be finished in time
#define SEARCH_END_LINE   125
#define SEARCH_LAST_LINE  159

struct RngSearch
{
    struct RngFilter filter;
    struct RngResult results[RNG_SEARCH_MAX_RESULTS];
    u8 resultCount;
    u8 foundHere;                       // Results that belong to the current advance
    u8 shownHere;                       // How many of those were already on earlier pages
    bool8 isPageFull;                   // More results than fit
    u8 leadNature;                      // For Synchronize, or NUM_NATURES
    bool8 isIdKnown;
    u16 shinyId;
    u32 state;                          // RNG state after 'advances' advances
    u32 advances;
    u32 firstAdvance;
    u32 eggDifference;                  // Between advances and the VBlank counter
    const struct WildPokemon *wildMons; // First of the current type
    struct RngEggParents parents;
};

static EWRAM_DATA struct RngSearch sSearch = {0};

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
    return RngSearch_IsTypeWild(type) || type == RNG_TYPE_STARTER;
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
    // This Egg also depends on how the advances and the VBlank counter differ, which isn't known in advance
    return type != RNG_TYPE_EGG;
}

static u32 CheckLead(void)
{
    sSearch.leadNature = NUM_NATURES;
    if (GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_EGG))
        return RNG_SEARCH_OK;

    switch (GetMonAbility(&gPlayerParty[0]))
    {
    case ABILITY_SYNCHRONIZE:
        sSearch.leadNature = GetNatureFromPersonality(GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY));
        return RNG_SEARCH_OK;
    case ABILITY_CUTE_CHARM:
    case ABILITY_MAGNET_PULL:
    case ABILITY_STATIC:
    case ABILITY_HUSTLE:
    case ABILITY_VITAL_SPIRIT:
    case ABILITY_PRESSURE:
        return RNG_SEARCH_LEAD_ABILITY;
    default:
        return RNG_SEARCH_OK;
    }
}

void RngSearch_GetEggParents(struct RngEggParents *parents)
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

    RngSearch_GetEggParents(&sSearch.parents);
    if (sSearch.parents.chance == 0)
        return RNG_SEARCH_NO_EGG_POSSIBLE;

    sSearch.eggDifference = RngHud_GetEggDifference();
    return RNG_SEARCH_OK;
}

static u32 PrepareEggIvs(void)
{
    if (gSaveBlock1Ptr->daycare.offspringPersonality == 0)
        return RNG_SEARCH_NO_EGG_WAITING;

    RngSearch_GetEggParents(&sSearch.parents);
    return RNG_SEARCH_OK;
}

u32 RngSearch_Start(const struct RngFilter *filter)
{
    u32 status = RNG_SEARCH_OK;
    u32 i;

    sSearch.filter = *filter;
    sSearch.resultCount = 0;
    sSearch.foundHere = 0;
    sSearch.shownHere = 0;
    sSearch.isPageFull = FALSE;
    sSearch.isIdKnown = RngId_IsKnown();
    sSearch.shinyId = HIHALF(RngId_GetKnown()) ^ LOHALF(RngId_GetKnown());
    if (filter->shiny && !sSearch.isIdKnown && RngSearch_TypeHasPersonality(filter->type))
        return RNG_SEARCH_NO_ID;

    if (filter->type == RNG_TYPE_STARTER)
    {
        if (FlagGet(FLAG_SYS_POKEMON_GET))
            status = RNG_SEARCH_HAS_STARTER;
    }
    else if (RngSearch_TypeHasSpecies(filter->type))
    {
        sSearch.wildMons = GetCurrentMapWildMons(filter->type);
        if (sSearch.wildMons == NULL)
            return RNG_SEARCH_NO_MONS;
        if (GetSafariZoneFlag())
            return RNG_SEARCH_SAFARI_ZONE;
        status = CheckLead();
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

    if (filter->fromReset && RngSearch_TypeCanStartFromReset(filter->type))
    {
        sSearch.state = 0;
        sSearch.advances = 0;
        sSearch.firstAdvance = MIN_WAIT;
    }
    else
    {
        sSearch.state = gRngValue;
        sSearch.advances = RngHud_GetAdvances();
        sSearch.firstAdvance = sSearch.advances + MIN_WAIT + RngHud_GetDelay(filter->type);
    }
    for (i = sSearch.advances; i < sSearch.firstAdvance; i++)
        sSearch.state = NEXT(sSearch.state);
    sSearch.advances = sSearch.firstAdvance;
    return RNG_SEARCH_OK;
}

u32 RngSearch_Restart(void)
{
    struct RngFilter filter = sSearch.filter;

    return RngSearch_Start(&filter);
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

static bool32 AreIvsHighEnough(const u8 *ivs)
{
    u32 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        if (ivs[i] < sSearch.filter.minIvs[i])
            return FALSE;
    }
    return TRUE;
}

static void RollsToIvs(u32 first, u32 second, u8 *ivs)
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
    result->isShiny = sSearch.isIdKnown && RngSearch_TypeHasPersonality(sSearch.filter.type)
                   && (HIHALF(personality) ^ LOHALF(personality) ^ sSearch.shinyId) < SHINY_ODDS;
    return result;
}

// 'state' is the state before the encounter
static void AddWildResult(u32 advances, u32 state, u32 personality, const u8 *ivs)
{
    struct RngResult *result;
    u16 species;
    u8 level;

    if (advances < sSearch.firstAdvance)
        return;

    state = NEXT(state);
    GetWildMonFromRolls(sSearch.wildMons, sSearch.filter.type, state >> 16, NEXT(state) >> 16, &species, &level);
    if (sSearch.filter.species != SPECIES_NONE && sSearch.filter.species != species)
        return;

    result = AddResult(advances, personality);
    if (result != NULL)
    {
        result->species = species;
        result->level = level;
        memcpy(result->ivs, ivs, NUM_STATS);
    }
}

// The game picks a nature, and then rolls personalities until one has that nature.
// 'state' is the state before the personality that was found, so go back from there and
// add every point at which an encounter would end up with this personality.
static void AddWildResults(u32 personality, u32 nature, const u8 *ivs)
{
    u32 state = sSearch.state;
    u32 advances = sSearch.advances;
    u32 low, high;

    for (;;)
    {
        // The states up to four rolls earlier
        u32 state1 = PREVIOUS(state);
        u32 state2 = PREVIOUS(state1);
        u32 state3 = PREVIOUS(state2);
        u32 state4 = PREVIOUS(state3);

        if (advances < sSearch.firstAdvance + 3)
            break;

        // 'state' is the result of the last roll before the personality
        if (sSearch.leadNature == NUM_NATURES)
        {
            if ((state >> 16) % NUM_NATURES == nature)
                AddWildResult(advances - 3, state3, personality, ivs);
        }
        else
        {
            // Synchronize worked
            if (nature == sSearch.leadNature && (state >> 16) % 2 == 0)
                AddWildResult(advances - 3, state3, personality, ivs);
            // Synchronize failed, so the nature was rolled after it
            if ((state >> 16) % NUM_NATURES == nature && (state1 >> 16) % 2 != 0)
                AddWildResult(advances - 4, state4, personality, ivs);
        }

        // Go back by one personality. With the right nature the game would have stopped there.
        high = state >> 16;
        low = state1 >> 16;
        if (GetNatureFromRolls(low, high) == nature)
            break;
        state = state2;
        advances -= 2;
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
    if (filter->shiny && (low ^ high ^ sSearch.shinyId) >= SHINY_ODDS)
        return;

    nature = GetNatureFromRolls(low, high);
    if (filter->nature != 0 && nature != filter->nature - 1)
        return;

    state = NEXT(state);
    first = state >> 16;
    second = NEXT(state) >> 16;
    RollsToIvs(first, second, ivs);
    if (!AreIvsHighEnough(ivs))
        return;

    if (RngSearch_IsTypeWild(filter->type))
    {
        AddWildResults(low | (high << 16), nature, ivs);
    }
    else
    {
        struct RngResult *result = AddResult(sSearch.advances, low | (high << 16));

        if (result != NULL)
        {
            memcpy(result->ivs, ivs, NUM_STATS);
            if (filter->type == RNG_TYPE_STARTER)
            {
                // The player decides this one
                result->species = filter->species;
                result->level = STARTER_LEVEL;
            }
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

u32 RngSearch_GetEggPersonality(const struct RngEggParents *parents, u32 *state, u32 vblankCounter)
{
    return RollEgg(parents, state, vblankCounter, 0);
}

static void SearchEgg(void)
{
    u32 state = sSearch.state;
    u32 personality = RollEgg(&sSearch.parents, &state, sSearch.advances - sSearch.eggDifference, sSearch.filter.nature);

    if (personality == 0)
        return;
    if (sSearch.filter.shiny && (LOHALF(personality) ^ HIHALF(personality) ^ sSearch.shinyId) >= SHINY_ODDS)
        return;
    AddResult(sSearch.advances, personality);
}

// See CreateBoxMon and InheritIVs
void RngSearch_GetEggIvs(const struct RngEggParents *parents, u32 *rngState, u8 *ivs)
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
    RollsToIvs(first, state >> 16, ivs);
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

    RngSearch_GetEggIvs(&sSearch.parents, &state, ivs);
    if (AreIvsHighEnough(ivs))
    {
        struct RngResult *result = AddResult(sSearch.advances, gSaveBlock1Ptr->daycare.offspringPersonality);

        if (result != NULL)
            memcpy(result->ivs, ivs, NUM_STATS);
    }
}

bool32 RngSearch_Run(void)
{
    u32 line;
    u32 count = (sSearch.filter.type == RNG_TYPE_EGG) ? ADVANCES_PER_CHECK_EGG : ADVANCES_PER_CHECK;

    do
    {
        u32 i;

        for (i = 0; i < count; i++)
        {
            if (sSearch.resultCount == RNG_SEARCH_MAX_RESULTS || sSearch.advances > RNG_SEARCH_LIMIT)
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
