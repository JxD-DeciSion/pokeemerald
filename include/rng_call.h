#ifndef GUARD_RNG_CALL_H
#define GUARD_RNG_CALL_H

// In normal mode, the display doesn't tell which advance an Egg was generated on. Whether somebody
// calls on the PokéNav is decided with the next random numbers, so the player can narrow it down from that.

// After an Egg was laid or received with a target for it
void RngCall_SetHit(u32 type, u32 target, u32 eggDifference, u32 endAdvances);

// Right before the random numbers for a call. Always returns TRUE.
bool32 RngCall_BeginCheck(void);

// From the RNG menu and back
void RngCall_OpenPage(u8 taskId);

#endif // GUARD_RNG_CALL_H
