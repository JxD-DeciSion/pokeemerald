#ifndef GUARD_RNG_ID_H
#define GUARD_RNG_ID_H

// Aiming for a Trainer ID (TID) and Secret ID (SID) when starting a new game.
// The TID is decided by when the player's name is confirmed, and becomes the seed of the RNG.
// The SID is decided by when the last text of Birch's speech is closed.

#define RNG_ID_MAX_RESULTS 8

struct RngIdFilter
{
    bool8 hasTid;
    bool8 hasSid;
    bool8 hasPid;
    u16 tid;
    u16 sid;
    u32 pid;     // Personality that should be shiny
};

struct RngIdResult
{
    u32 tidAdvances; // From the reset
    u32 sidAdvances; // From when the TID was decided
    u16 tid;
    u16 sid;
};

// Resets EWRAM without the filter and the target, so that they are still there for the next attempt
void RngId_ResetEwram(void);

// One of the last hits
struct RngLogEntry
{
    u32 advances;
    s16 offset;        // From the target
    u16 species;       // Or SPECIES_NONE
    u8 type;           // RNG_TYPE or RNG_HIT
    u8 nature;
    bool8 isShiny;
    bool8 hasTarget;
};

#define RNG_LOG_SIZE 8

// What was learned from earlier attempts is kept too, because the save file might not have it yet
struct RngKept
{
    u16 delays[RNG_TYPE_STARTER];
    struct RngReaction reaction;
    struct RngSignals signals;
    bool8 hasReaction; // And the signals
    bool8 hasSettings;
    struct RngSettings settings;
    struct RngFilterExtra filterExtra;
    u32 listOwner;     // Trainer ID of the save file that the list belongs to
    struct RngTargetList list;
    struct RngLogEntry log[RNG_LOG_SIZE]; // The latest first
    u8 logCount;
    u8 battleTool;     // RNG_BATTLE
    u16 ball;
    u16 pickupItem;    // Or ITEM_NONE for any
    u16 battleDelays[RNG_BATTLE_DELAY_COUNT];
    u32 sidOwner;      // Trainer ID of the save file that the rest belongs to
    struct RngSidSearch sidSearch;
    u16 enteredSid;
    bool8 hasEnteredSid;
};

struct RngKept *RngId_GetKept(void);

struct RngIdFilter *RngId_GetFilter(void);
bool32 RngId_IsFilterEmpty(void);
bool32 RngId_NeedsSid(void);
bool32 RngId_IsWantedPidShiny(u32 trainerId);

void RngId_StartSearch(void);
void RngId_ClearResults(void); // To continue the search with the next results
bool32 RngId_RunSearch(void);  // Searches for part of a frame. Returns FALSE when it has stopped
u32 RngId_GetProgress(void);
u32 RngId_GetResultCount(void);
const struct RngIdResult *RngId_GetResult(u32 index);

void RngId_SetTarget(const struct RngIdResult *result);
void RngId_SetTargetFrame(u32 advances); // For any TID
u32 RngId_GetTargetFrame(void);
void RngId_ClearTarget(void);
bool32 RngId_IsTargetSet(void);
bool32 RngId_IsTargetVisible(void);

// The Trainer ID (SID in the upper half) as far as the player is meant to know it
bool32 RngId_IsEasyMode(void); // Or clock mode, which is easy too
bool32 RngId_IsClockMode(void);
void RngId_SetClockMode(bool32 enabled); // Not in normal mode
void RngId_SeedFromClock(void);          // In clock mode, when continuing the game
bool32 RngId_IsKnown(void);
u32 RngId_GetKnown(void);
bool32 RngId_IsKnownShiny(u32 personality);
u32 RngId_GetTid(void);

// What the player found out about the SID in normal mode. It survives a reset without saving.
void RngId_LoadSid(void);  // After loading the save file
void RngId_StoreSid(void); // After changing any of it
void RngId_SeeShiny(u32 personality); // Does nothing if it isn't
bool32 RngId_IsSidConfirmed(void);    // Whether the SID that was entered explains the shiny Pokémon that was seen

// The SIDs around the time that the player measured
u32 RngId_GetCandidateAdvances(void); // From when the TID was decided
u16 RngId_GetSidAt(u32 advances);

// While starting a new game
void RngId_ChooseMode(u32 mode);
void RngId_StartNaming(void);
void RngId_StartSpeech(u16 tid);
void RngId_FinishNewGame(void);
bool32 RngId_IsAimingForSid(void);
void RngId_UpdateTarget(u32 advances);       // Looks for the next chance to get the SID
bool32 RngId_GetTarget(u32 *advances, u16 *id); // FALSE if there is nothing to aim for right now
u32 RngId_TimeToAdvances(u32 time);          // From confirming the name to what is shown when closing the last text
u32 RngId_AdvancesToTime(u32 advances);
u32 RngId_GetDelay(void);                    // From the button press until the ID is decided

#endif // GUARD_RNG_ID_H
