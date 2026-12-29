#ifndef GUARD_RNG_PLAN_H
#define GUARD_RNG_PLAN_H

// Finds the SID for a new game that makes the best Pokémon shiny.
// After a reset the RNG always goes through the same Pokémon, only the TID and the SID decide which of them are shiny.
// So this collects the good ones and groups them by the IDs that would make them shiny.

struct RngResult;

#define RNG_PLAN_PAGE_SIZE 8
#define RNG_PLAN_IDS_PER_GROUP SHINY_ODDS // SIDs in a row that make the same personalities shiny

enum {
    RNG_PLAN_SORT_IVS,
    RNG_PLAN_SORT_COUNT,
    RNG_PLAN_SORT_ADVANCES,
    RNG_PLAN_SORT_MODES,
};

struct RngPlanSettings *RngPlan_GetSettings(void);
void RngPlan_ResetSettings(void);
void RngPlan_SetSeed(u32 seed, u32 advances); // Also makes the search long enough for the advances
u32 RngPlan_GetMinutes(void);
void RngPlan_ChangeMinutes(s32 change);
void RngPlan_ChangePlace(s32 change);      // Within the current type
void RngPlan_ChangeType(s32 change);
u8 *RngPlan_AddPlaceName(u8 *dest);        // Without EOS, like the functions of rng_text.h

u32 RngPlan_Start(void);                   // Returns an RNG_SEARCH status
bool32 RngPlan_Run(void);                  // Searches for part of a frame. Returns FALSE when it is finished
void RngPlan_Stop(void);                   // Has to be called in the end
u32 RngPlan_GetSort(void);
void RngPlan_ChangeSort(void);

// Shows the groups, or the Pokémon of one group
void RngPlan_OpenGroup(u32 index);         // On the current page
void RngPlan_CloseGroup(void);
bool32 RngPlan_IsGroupOpen(void);
u32 RngPlan_GetPage(void);
u32 RngPlan_GetPageCount(void);
void RngPlan_ChangePage(s32 change);
u32 RngPlan_GetResultCount(void);          // On the current page, as well as the following
const struct RngResult *RngPlan_GetResult(u32 index); // The best one of a group
u32 RngPlan_GetGroupSize(u32 index);
u16 RngPlan_GetFirstSid(u32 index, u32 tid);

void RngPlan_Choose(u32 index);            // Makes it the shiny PID of the Trainer ID menu
void RngPlan_StartNewGame(u32 trainerId);  // Sets the start seed, and adds the chosen ones to the target list

#endif // GUARD_RNG_PLAN_H
