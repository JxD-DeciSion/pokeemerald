#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "mail.h"
#include "nuzlocke.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "task.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"

#define NOT_COUNTED_BATTLES (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_WALLY_TUTORIAL     \
                           | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_FRONTIER                       \
                           | BATTLE_TYPE_TRAINER_HILL                                                 \
                           | BATTLE_TYPE_INGAME_PARTNER) // The party is restored after these

STATIC_ASSERT((MAPSEC_NONE + 7) / 8 <= sizeof(((struct ComfortSettings *)NULL)->nuzlockeAreas), NuzlockeAreasTooSmall)

static EWRAM_DATA bool8 sIsCatchForbidden = FALSE;
static EWRAM_DATA const u8 *sWhiteOutScript = NULL;

const u8 gText_NuzlockeCantCatch[] = _("You've already met the one POKéMON\nyou may catch in this area.{PAUSE_UNTIL_PRESS}");

// The rules begin with the first Poké Balls, right after the Pokédex. The Battle Frontier has its own rules
static bool32 IsActive(void)
{
    u32 area = GetCurrentRegionMapSectionId();

    return gSaveBlock2Ptr->comfort.nuzlocke == NUZLOCKE_ON
        && FlagGet(FLAG_SYS_POKEDEX_GET)
        && area != MAPSEC_BATTLE_FRONTIER
        && area != MAPSEC_TRAINER_HILL;
}

void Nuzlocke_OnWildBattle(void)
{
    u32 area = GetCurrentRegionMapSectionId();

    if (!IsActive() || area >= MAPSEC_NONE)
        return;

    if (gSaveBlock2Ptr->comfort.nuzlockeAreas[area / 8] & (1 << (area % 8)))
        sIsCatchForbidden = !IsMonShiny(&gEnemyParty[0]); // Shiny Pokémon are always allowed
    else
        gSaveBlock2Ptr->comfort.nuzlockeAreas[area / 8] |= 1 << (area % 8);
}

bool32 Nuzlocke_IsCatchForbidden(void)
{
    return sIsCatchForbidden;
}

bool32 Nuzlocke_IsDead(struct Pokemon *mon)
{
    return gSaveBlock2Ptr->comfort.nuzlocke == NUZLOCKE_ON && mon->box.nuzlockeFainted;
}

bool32 Nuzlocke_CanRevive(struct Pokemon *mon)
{
    return !IsActive() && !Nuzlocke_IsDead(mon);
}

static bool32 IsUsableSpecies(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    return species != SPECIES_NONE && species != SPECIES_EGG;
}

void Nuzlocke_OnPoisonFaint(struct Pokemon *mon)
{
    if (IsActive())
        mon->box.nuzlockeFainted = TRUE;
}

void Nuzlocke_OnBattleEnd(void)
{
    u32 i;

    sIsCatchForbidden = FALSE;
    if (!IsActive() || gBattleTypeFlags & NOT_COUNTED_BATTLES)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsUsableSpecies(&gPlayerParty[i]) && GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
            gPlayerParty[i].box.nuzlockeFainted = TRUE;
    }
}

static struct BoxPokemon *FindLivingBoxMon(u32 *boxId, u32 *boxPosition)
{
    for (*boxId = 0; *boxId < TOTAL_BOXES_COUNT; (*boxId)++)
    {
        for (*boxPosition = 0; *boxPosition < IN_BOX_COUNT; (*boxPosition)++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(*boxId, *boxPosition);
            u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);

            if (species != SPECIES_NONE && species != SPECIES_EGG && !boxMon->nuzlockeFainted)
                return boxMon;
        }
    }
    return NULL;
}

// Called after healing the party. If nobody could be healed, a Pokémon from the Boxes takes over
void Nuzlocke_OnWhiteOut(void)
{
    struct Pokemon mon;
    struct BoxPokemon *boxMon;
    u32 boxId, boxPosition, i;

    sWhiteOutScript = NULL;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsUsableSpecies(&gPlayerParty[i]) && !Nuzlocke_IsDead(&gPlayerParty[i]))
            return;
    }

    boxMon = FindLivingBoxMon(&boxId, &boxPosition);
    if (boxMon == NULL)
    {
        gSaveBlock2Ptr->comfort.nuzlocke = NUZLOCKE_LOST;
        HealPlayerParty();
        sWhiteOutScript = EventScript_NuzlockeLost;
        return;
    }

    BoxMonToMon(boxMon, &mon);
    CalculatePlayerPartyCount();
    if (gPlayerPartyCount < PARTY_SIZE)
    {
        ZeroBoxMonAt(boxId, boxPosition);
        gPlayerParty[gPlayerPartyCount] = mon;
        CalculatePlayerPartyCount();
    }
    else
    {
        // The Boxes can't store mail
        if (MonHasMail(&gPlayerParty[0]))
            TakeMailFromMon(&gPlayerParty[0]);
        SetBoxMonAt(boxId, boxPosition, &gPlayerParty[0].box);
        gPlayerParty[0] = mon;
    }
    GetMonData(&mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    sWhiteOutScript = EventScript_NuzlockeReplaced;
}

static void Task_ShowWhiteOutMessage(u8 taskId)
{
    if (!gPaletteFade.active && !ArePlayerFieldControlsLocked())
    {
        ScriptContext_SetupScript(sWhiteOutScript);
        DestroyTask(taskId);
    }
}

// Waits until the player is back on the map
void Nuzlocke_ShowWhiteOutMessage(void)
{
    if (sWhiteOutScript != NULL)
        CreateTask(Task_ShowWhiteOutMessage, 80);
}
