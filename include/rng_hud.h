#ifndef GUARD_RNG_HUD_H
#define GUARD_RNG_HUD_H

#include "constants/rng.h"

// On-screen display for RNG manipulation. It never uses the RNG itself,
// so the sequence of random numbers is the same as in the original game.

struct Pokemon;

// Used like an RNG_TYPE, but not for a Pokémon
#define RNG_HIT_TID     (RNG_TYPE_COUNT + 0)
#define RNG_HIT_SID     (RNG_TYPE_COUNT + 1)
#define RNG_HIT_BALL    (RNG_TYPE_COUNT + 2) // These are in the order of RNG_BATTLE_KIND
#define RNG_HIT_PICKUP  (RNG_TYPE_COUNT + 3)
#define RNG_HIT_POKERUS (RNG_TYPE_COUNT + 4)
#define RNG_HIT_COUNT   (RNG_TYPE_COUNT + 5)

// Number of Random() calls needed to get from seed 0 to the given RNG state.
u32 RngHud_StateToAdvances(u32 state);

// Advances from the last press of A until the Pokémon is generated. The game waits until exactly then,
// so that the countdown is right from the first attempt on. Each is a bit longer than it takes anyway.
#define SWEET_SCENT_DELAY       100 // From the start menu
#define SWEET_SCENT_PARTY_DELAY 300 // From the party menu
#define ROCK_SMASH_DELAY        210 // From closing the message
#define ROCK_SMASH_PARTY_DELAY  300
#define FISHING_DELAY           15  // From closing the message that a Pokémon is on the hook

// Number of Random() calls since the RNG was last seeded.
u32 RngHud_GetAdvances(void);

// The RNG state after a number of advances from the seed
u32 RngHud_AdvancesToState(u32 seed, u32 advances);

// At the last press of A
u32 RngHud_GetPressAdvances(void);

// Changes the RNG to what it will be at that number of advances, without waiting for it
void RngHud_SkipTo(u32 advances);

// Advances from which the RNG starts each time the game is continued, so that high ones don't take days. 0 for none
u32 RngHud_GetOffset(void);
void RngHud_SetOffset(u32 offset); // Also goes there right away
void RngHud_ApplyOffset(void);     // When continuing the game, after seeding the RNG

// How far the advances are ahead of the VBlank counter, which is the other half of an Egg's personality.
u32 RngHud_GetEggDifference(void);

// Call right before the first Random() call that belongs to a Pokémon, with its RNG_TYPE,
// and one of the End functions afterwards to show it as the last hit.
// VBlank doesn't advance the RNG in between.
void RngHud_BeginHit(u32 type);
void RngHud_SetHitByStep(void); // After RngHud_BeginHit, if no button press led to it. The countdown learns nothing from it then
void RngHud_EndHit(struct Pokemon *mon);
void RngHud_EndEggHit(u32 personality); // With 0 if there was no Egg. Leaves the RNG locked until the step is over
void RngHud_EndIdHit(u32 trainerId);
void RngHud_CancelHit(void);

// Makes the Pokémon come a fixed number of advances after the last press of A. Start it right after the press,
// and don't go on until it's almost over. RngHud_FinishDelay waits for the rest, up to a number of rolls
// before the Pokémon. RngHud_EndDelay has to be called afterwards, even if there was no Pokémon.
void RngHud_StartDelay(u32 delay);
bool32 RngHud_IsDelayAlmostOver(void);
void RngHud_FinishDelay(u32 rolls);
void RngHud_EndDelay(void);

// Advances from the button press until the Pokémon is generated, or 0 if that isn't known yet
u32 RngHud_GetDelay(u32 type);

void RngHud_SetTarget(u32 type, u32 advances, bool32 fromReset);
void RngHud_ClearTarget(void);

// People who move on their own change which Egg there will be, so they stop while aiming for one.
bool32 RngHud_ArePeoplePaused(void);

void RngHud_Update(void); // Once per main loop iteration, after reading the keys
void RngHud_Draw(void);   // At the end of each main callback that should show the display
void RngHud_DrawPartyMenu(void); // Same, but in the party menu, from where the field moves take longer
void RngHud_DrawNewGame(bool32 atBottom); // Same, but before the game starts. Shows the target for the Trainer ID
void RngHud_VBlank(void);
bool32 RngHud_IsVisible(void); // In the last frame

#endif // GUARD_RNG_HUD_H
