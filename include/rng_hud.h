#ifndef GUARD_RNG_HUD_H
#define GUARD_RNG_HUD_H

// On-screen display for RNG manipulation. It only ever reads the RNG state,
// so the sequence of random numbers is the same as in the original game.

struct Pokemon;

// Number of Random() calls needed to get from seed 0 to the given RNG state.
u32 RngStateToAdvances(u32 state);

// Call right before the first Random() call that belongs to a Pokémon,
// and again with the finished Pokémon, to show it as the last hit.
void RngHud_BeginHit(void);
void RngHud_EndHit(struct Pokemon *mon);

void RngHud_HandleInput(void); // Once per main loop iteration, after reading the keys
void RngHud_Draw(void);        // At the end of each main callback that should show the display
void RngHud_VBlank(void);

#endif // GUARD_RNG_HUD_H
