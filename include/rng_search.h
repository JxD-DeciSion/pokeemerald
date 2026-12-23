#ifndef GUARD_RNG_SEARCH_H
#define GUARD_RNG_SEARCH_H

// Finds the RNG advances that give a wanted Pokémon, by calculating what the game would generate.

#include "constants/rng.h"

#define RNG_SEARCH_MAX_RESULTS 8
#define RNG_SEARCH_LIMIT 9999999 // Highest advance that is searched, about 46 hours

enum {
    RNG_SEARCH_OK,
    RNG_SEARCH_NO_MONS,          // No Pokémon of this type on the current map
    RNG_SEARCH_LEAD_ABILITY,     // The lead's ability uses the RNG in a way that isn't supported
    RNG_SEARCH_SAFARI_ZONE,      // Pokéblocks change natures there
    RNG_SEARCH_NO_EGG_POSSIBLE,
    RNG_SEARCH_NO_EGG_WAITING,
    RNG_SEARCH_NO_ID,            // Can't tell what is shiny without the Trainer ID
    RNG_SEARCH_HAS_STARTER,
    RNG_SEARCH_EGG_WAITING,      // No new Egg as long as one is waiting
};

struct RngFilter
{
    u8 type;
    bool8 fromReset;
    bool8 shiny;
    u8 nature;              // Nature + 1, or 0 for any
    u16 species;            // Or SPECIES_NONE for any
    u8 minIvs[NUM_STATS];   // In the order of gRngIvOrder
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

extern const u8 gRngIvOrder[NUM_STATS];

bool32 RngSearch_TypeHasSpecies(u32 type);
bool32 RngSearch_IsTypeWild(u32 type);
bool32 RngSearch_TypeHasPersonality(u32 type);
bool32 RngSearch_TypeHasIvs(u32 type);
bool32 RngSearch_TypeCanStartFromReset(u32 type);

u32 RngSearch_Start(const struct RngFilter *filter);
u32 RngSearch_Restart(void);          // With the same filter, from the current state
void RngSearch_ClearResults(void);    // To continue the search with the next results
bool32 RngSearch_Run(void);           // Searches for part of a frame. Returns FALSE when it has stopped
const struct RngFilter *RngSearch_GetFilter(void);
u32 RngSearch_GetProgress(void);      // The advance that the search has got to
u32 RngSearch_GetResultCount(void);
const struct RngResult *RngSearch_GetResult(u32 index);

#endif // GUARD_RNG_SEARCH_H
