#ifndef GUARD_RNG_TIMER_H
#define GUARD_RNG_TIMER_H

// The metronome that counts down to a target, and how late the player usually presses the button after it

enum {
    RNG_SIGNAL_NONE,
    RNG_SIGNAL_TICK,
    RNG_SIGNAL_FINAL,
};

// Once per main loop iteration. 'remaining' is the time until the final signal in advances or frames
void RngTimer_Update(bool32 hasTarget, s32 remaining);
u32 RngTimer_GetInterval(void); // Between two signals
u32 RngTimer_GetSignal(void); // For flashing along with the sound
bool32 RngTimer_IsTraining(void);

// How much earlier than the button press the final signal has to be, in advances.
// This is the reaction time, corrected by the shift that the player chose.
s32 RngTimer_GetLead(void);
u8 *RngTimer_AddShift(u8 *dest);
void RngTimer_ChangeShift(s32 change);

// How late the player presses the button after the final signal. The shift makes no difference to it.
s32 RngTimer_GetReaction(void);
void RngTimer_AddReaction(s32 reaction);
void RngTimer_CopyToSave(void);

// The menu item for it
u8 *RngTimer_AddMenuValue(u8 *dest);
const u8 *RngTimer_GetMenuHelp(void);
bool32 RngTimer_HandleMenuInput(u8 taskId, void (*returnToMenu)(u8 taskId)); // TRUE if the value changed

#endif // GUARD_RNG_TIMER_H
