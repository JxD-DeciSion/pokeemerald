#ifndef GUARD_NUZLOCKE_H
#define GUARD_NUZLOCKE_H

enum {
    NUZLOCKE_OFF,
    NUZLOCKE_ON,
    NUZLOCKE_LOST, // No Pokémon was left. The game goes on without the rules
};

// The choice before a new game
void CB2_InitNuzlockeMenu(void);
void Nuzlocke_StartNewGame(void);

// Only the first wild Pokémon of an area can be caught
void Nuzlocke_OnWildBattle(void);
bool32 Nuzlocke_IsCatchForbidden(void);

// Pokémon that faint can't be healed anymore
bool32 Nuzlocke_IsDead(struct Pokemon *mon);
bool32 Nuzlocke_CanRevive(struct Pokemon *mon);
void Nuzlocke_OnPoisonFaint(struct Pokemon *mon);
void Nuzlocke_OnBattleEnd(void);
void Nuzlocke_OnWhiteOut(void);
void Nuzlocke_ShowWhiteOutMessage(void);

extern const u8 gText_NuzlockeCantCatch[];
extern const u8 EventScript_NuzlockeReplaced[];
extern const u8 EventScript_NuzlockeLost[];

#endif // GUARD_NUZLOCKE_H
