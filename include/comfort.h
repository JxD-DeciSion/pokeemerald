#ifndef GUARD_COMFORT_H
#define GUARD_COMFORT_H

// Conveniences that the original game doesn't have. All of them are off by default.
// The order is part of the save data
enum ComfortOption
{
    COMFORT_RUN_INDOORS,
    COMFORT_ALWAYS_RUN,
    COMFORT_INSTANT_TEXT,
    COMFORT_REPEL_PROMPT,
    COMFORT_FIELD_PC,
    COMFORT_FORGET_HMS,
    COMFORT_FIELD_HMS,
    COMFORT_REUSE_TMS,
    COMFORT_MOVE_EFFECT,
    COMFORT_FAST_BATTLES,
    COMFORT_QUICK_BALL,
    COMFORT_MULTI_SELECT,
    COMFORT_LEVEL_CAP,
    COMFORT_EDIT_POKEMON,
    COMFORT_EV_YIELD,
    COMFORT_OPTIONS_COUNT
};

bool32 Comfort_IsOn(enum ComfortOption option);
bool32 Comfort_CanUseUntaughtHm(struct Pokemon *mon, u16 move);
const u8 *Comfort_GetMoveEffectText(u16 move, u8 target);
u32 Comfort_GetBattleWait(u32 frames);
u32 Comfort_GetBattleBarSteps(s32 maxValue);
void Comfort_SetLastBall(u16 itemId);
u16 Comfort_GetQuickBall(void);
u32 Comfort_GetNextLevelCap(void);
bool32 Comfort_IsAtLevelCap(struct Pokemon *mon);
u32 Comfort_LimitExpGain(struct BoxPokemon *mon, u32 exp);
u32 Comfort_BufferEvYields(u8 *dest);
void Comfort_SetLastRepel(u16 itemId);
void Comfort_FindNextRepel(void);
void Comfort_UseNextRepel(void);

#endif // GUARD_COMFORT_H
