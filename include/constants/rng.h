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

#define RNG_TARGET_LIST_SIZE 6

// Chosen when starting a new game
#define RNG_MODE_EASY   0 // The TID and SID are shown and used for searches
                        // 1 was a mode in which the player had to find them out. It's the same as 0 now
#define RNG_MODE_CLOCK  2 // Like easy, but the RNG is seeded from the clock when continuing the game
#define RNG_MODE_SEED   3 // Like easy, but the RNG always starts from the chosen seed when continuing the game

// What a personality is wanted for
#define RNG_SPECIAL_ANY    0
#define RNG_SPECIAL_SHINY  1
#define RNG_SPECIAL_MIRAGE 2 // Makes Mirage Island appear today
#define RNG_SPECIAL_COUNT  3

#define RNG_GENDER_ANY    0
#define RNG_GENDER_MALE   1
#define RNG_GENDER_FEMALE 2
#define RNG_GENDER_COUNT  3

// Countdowns for things in battle
#define RNG_BATTLE_OFF     0
#define RNG_BATTLE_CATCH   1
#define RNG_BATTLE_PICKUP  2
#define RNG_BATTLE_POKERUS 3
#define RNG_BATTLE_COUNT   4

// How long these take is measured separately
#define RNG_BATTLE_DELAY_BALL        0 // From the bag
#define RNG_BATTLE_DELAY_SAFARI_BALL 1
#define RNG_BATTLE_DELAY_PICKUP      2
#define RNG_BATTLE_DELAY_POKERUS     3
#define RNG_BATTLE_DELAY_QUICK_BALL  4 // From the action menu
#define RNG_BATTLE_DELAY_COUNT       5

#endif // GUARD_CONSTANTS_RNG_H
