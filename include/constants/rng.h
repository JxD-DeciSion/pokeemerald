#ifndef GUARD_CONSTANTS_RNG_H
#define GUARD_CONSTANTS_RNG_H

// Ways to get a Pokémon that use the RNG differently.
// These are used as indices in the save file.
#define RNG_TYPE_STATIC      0 // Gifts and Pokémon that are met in a fixed place
#define RNG_TYPE_GRASS       1
#define RNG_TYPE_SURF        2
#define RNG_TYPE_OLD_ROD     3
#define RNG_TYPE_GOOD_ROD    4
#define RNG_TYPE_SUPER_ROD   5
#define RNG_TYPE_ROCK_SMASH  6
#define RNG_TYPE_EGG         7 // When the Day Care gets an Egg. Decides everything but the IVs
#define RNG_TYPE_EGG_IVS     8 // When receiving the Egg from the Day Care Man
#define RNG_TYPE_STARTER     9 // The only one that always takes the same time after the button press
#define RNG_TYPE_COUNT       10

// How many of the last reaction times are used for the average
#define RNG_REACTION_COUNT 8

// Chosen when starting a new game
#define RNG_MODE_EASY   0 // The TID and SID are shown and used for searches
#define RNG_MODE_NORMAL 1 // The player has to find them out and enter them

#endif // GUARD_CONSTANTS_RNG_H
