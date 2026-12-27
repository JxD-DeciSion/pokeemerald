#ifndef GUARD_RNG_BATTLE_H
#define GUARD_RNG_BATTLE_H

// Countdowns for what is decided in battle: whether a ball catches the wild Pokémon,
// and afterwards Pickup and Pokérus

enum {
    RNG_BATTLE_KIND_BALL,
    RNG_BATTLE_KIND_PICKUP,
    RNG_BATTLE_KIND_POKERUS,
};

u32 RngBattle_GetTool(void);
void RngBattle_ChangeTool(s32 change);
u16 RngBattle_GetPickupItem(void);     // Or ITEM_NONE for any
void RngBattle_ChangePickupItem(s32 change);

void RngBattle_Update(u32 advances);   // Once per main loop iteration in battle, including its other screens
bool32 RngBattle_IsShown(void);
bool32 RngBattle_IsInBattleScreen(void); // And not in the bag, for example
u8 *RngBattle_AddText(u8 *dest, u32 advances);
bool32 RngBattle_GetRemaining(u32 advances, s32 *remaining); // Until the final signal, in frames. FALSE without one

void RngBattle_UseBall(void);          // When choosing it in the bag
void RngBattle_UseQuickBall(void);     // When throwing it from the action menu
void RngBattle_BeginHit(u32 kind);     // Right before the first random number for it
void RngBattle_EndHit(void);

#endif // GUARD_RNG_BATTLE_H
