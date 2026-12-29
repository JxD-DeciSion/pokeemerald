#ifndef GUARD_RNG_SEEDS_H
#define GUARD_RNG_SEEDS_H

// Start seeds that lead to a Pokémon with perfect or almost perfect IVs within a short time

#define RNG_SEEDS_COUNT 20

u32 RngSeeds_GetSeed(u32 index);
u32 RngSeeds_GetAdvances(u32 index);      // To the Pokémon
u32 RngSeeds_GetPersonality(u32 index);
u32 RngSeeds_Find(u32 seed);              // Its index, or RNG_SEEDS_COUNT
u8 *RngSeeds_AddIvs(u8 *dest, u32 index);

void RngSeeds_OpenPage(u8 taskId);        // For choosing the seed of the plan in rng_plan.c

#endif // GUARD_RNG_SEEDS_H
