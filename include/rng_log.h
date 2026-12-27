#ifndef GUARD_RNG_LOG_H
#define GUARD_RNG_LOG_H

struct RngLogEntry;

// The last hits, which are only kept until turning off the game
void RngLog_Add(const struct RngLogEntry *entry);
u32 RngLog_GetCount(void);
void RngLog_OpenPage(u8 taskId);

// Targets to aim for one after the other
bool32 RngList_Add(const struct RngListedTarget *target); // FALSE if it's full
u32 RngList_GetCount(void);
void RngList_HandleHit(u32 type, u32 advances);           // One that was hit exactly is done
void RngList_StopAutomatic(void);
void RngList_Update(u32 advances);                        // Goes on to the next one if the target is over
void RngList_OpenPage(u8 taskId);

#endif // GUARD_RNG_LOG_H
