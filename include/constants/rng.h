#ifndef GUARD_CONSTANTS_RNG_H
#define GUARD_CONSTANTS_RNG_H

// Ways to get a Pokémon that use the RNG differently.
// These are used as indices in the save file.
#define RNG_TYPE_STATIC      0 // Gifts, starters and Pokémon that are met in a fixed place
#define RNG_TYPE_GRASS       1
#define RNG_TYPE_SURF        2
#define RNG_TYPE_OLD_ROD     3
#define RNG_TYPE_GOOD_ROD    4
#define RNG_TYPE_SUPER_ROD   5
#define RNG_TYPE_ROCK_SMASH  6
#define RNG_TYPE_EGG         7 // When the Day Care gets an Egg. Decides everything but the IVs
#define RNG_TYPE_EGG_IVS     8 // When receiving the Egg from the Day Care Man
#define RNG_TYPE_COUNT       9

#endif // GUARD_CONSTANTS_RNG_H
