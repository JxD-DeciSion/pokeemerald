#ifndef GUARD_WILD_ENCOUNTER_H
#define GUARD_WILD_ENCOUNTER_H

#include "constants/wild_encounter.h"

#define NUM_FEEBAS_SPOTS 6

struct WildPokemon
{
    u8 minLevel;
    u8 maxLevel;
    u16 species;
};

struct WildPokemonInfo
{
    u8 encounterRate;
    const struct WildPokemon *wildPokemon;
};

struct WildPokemonHeader
{
    u8 mapGroup;
    u8 mapNum;
    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;
    const struct WildPokemonInfo *rockSmashMonsInfo;
    const struct WildPokemonInfo *fishingMonsInfo;
};

extern const struct WildPokemonHeader gWildMonHeaders[];
extern const struct WildPokemon gWildFeebas;

void DisableWildEncounters(bool8 disabled);
bool8 StandardWildEncounter(u16 curMetatileBehavior, u16 prevMetatileBehavior);
bool8 SweetScentWildEncounter(void);
bool8 DoesCurrentMapHaveFishingMons(void);
void FishingWildEncounter(u8 rod);
u16 GetLocalWildMon(bool8 *isWaterMon);
u16 GetLocalWaterMon(void);
bool8 UpdateRepelCounter(void);

u16 GetCurrentMapWildMonHeaderId(void);
const struct WildPokemon *GetHeaderWildMons(u32 headerId, u32 rngType); // Of gWildMonHeaders
const struct WildPokemon *GetCurrentMapWildMons(u32 rngType);
void GetWildMonSlots(u32 rngType, u32 *first, u32 *count);
u32 GetRockSmashEncounterRate(u32 headerId, bool32 ignorePlayer);
bool32 IsEncounterRollLucky(u16 random, u32 encounterRate);
u32 GetWildMonIndexFromRoll(u32 rngType, u16 random);
u32 GetWildMonSlotsForAbility(const struct WildPokemon *wildMons, u32 rngType, u32 ability, u8 *indexes);
bool32 IsOnRoute119(void);
bool32 IsFacingFeebasSpot(void);
void GetFeebasSpotCoords(struct Coords16 *coords); // Of NUM_FEEBAS_SPOTS

#endif // GUARD_WILD_ENCOUNTER_H
