#ifndef GUARD_RNG_SEARCH_H
#define GUARD_RNG_SEARCH_H

// Finds the RNG advances that give a wanted Pokémon, by calculating what the game would generate.

#include "constants/rng.h"

#define RNG_SEARCH_MAX_RESULTS 8
#define RNG_SEARCH_LIMIT 9999999 // Highest advance that is searched, about 46 hours

#define MIN_HIDDEN_POWER 30
#define MAX_HIDDEN_POWER 70

enum {
    RNG_SEARCH_OK,
    RNG_SEARCH_NO_MONS,          // No Pokémon of this type on the current map
    RNG_SEARCH_NO_FEEBAS,        // Not at one of its spots
    RNG_SEARCH_NO_EGG_POSSIBLE,
    RNG_SEARCH_NO_EGG_WAITING,
    RNG_SEARCH_HAS_STARTER,
    RNG_SEARCH_EGG_WAITING,      // No new Egg as long as one is waiting
};

struct RngResult
{
    u32 advances;
    u32 personality;
    u16 species;
    u8 level;
    bool8 isShiny;
    u8 ivs[NUM_STATS];
};

struct RngStaticMon
{
    u16 map;
    u16 species;
    u8 level;
};

extern const u8 gRngIvOrder[NUM_STATS];

bool32 RngSearch_TypeHasSpecies(u32 type);
bool32 RngSearch_IsTypeWild(u32 type);
bool32 RngSearch_TypeHasPersonality(u32 type);
bool32 RngSearch_TypeHasIvs(u32 type);
bool32 RngSearch_TypeCanStartFromReset(u32 type);

bool32 RngSearch_CanFilterGender(const struct RngFilter *filter);
bool32 RngSearch_CanFilterAbility(const struct RngFilter *filter);
u16 RngSearch_GetStaticSpecies(u32 index); // On the current map, SPECIES_NONE after the last one
void RngSearch_RollsToIvs(u32 first, u32 second, u8 *ivs);
u32 RngSearch_GetHiddenPower(const u8 *ivs, u32 *type); // The IVs are in the order of gRngIvOrder

u32 RngSearch_Start(const struct RngFilter *filter, const struct RngFilterExtra *extra);
// For planning a new game: ignores the save file, the party and who is shiny, and starts from the next reset.
// The place is an index of gWildMonHeaders, or for RNG_TYPE_STATIC one for RngSearch_GetStaticEntry.
u32 RngSearch_StartPlan(const struct RngFilter *filter, const struct RngFilterExtra *extra, u32 place, u32 minIvSum, u32 seed);
void RngSearch_SetMinIvSum(u32 minIvSum);
const struct RngStaticMon *RngSearch_GetStaticEntry(u32 index); // On any map, NULL after the last one
u32 RngSearch_Restart(void);          // With the same filter, from the current state
void RngSearch_ClearResults(void);    // To continue the search with the next results
bool32 RngSearch_Run(void);           // Searches for part of a frame. Returns FALSE when it has stopped
const struct RngFilter *RngSearch_GetFilter(void);
u32 RngSearch_GetProgress(void);      // The advance that the search has got to
u32 RngSearch_GetResultCount(void);
const struct RngResult *RngSearch_GetResult(u32 index);

#endif // GUARD_RNG_SEARCH_H
