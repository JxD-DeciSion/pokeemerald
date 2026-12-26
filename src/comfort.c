#include "global.h"
#include "comfort.h"
#include "event_data.h"
#include "item.h"
#include "party_menu.h"
#include "pokemon.h"
#include "constants/items.h"

bool32 Comfort_IsOn(enum ComfortOption option)
{
    return (gSaveBlock2Ptr->comfort.options >> option) & 1;
}

// Whether the Pokémon could learn this HM move from an HM in the Bag.
// The callers check for the Badge, like they do for moves that a Pokémon knows
bool32 Comfort_CanUseUntaughtHm(struct Pokemon *mon, u16 move)
{
    u32 itemId;

    if (!Comfort_IsOn(COMFORT_FIELD_HMS) || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;

    for (itemId = ITEM_HM01; itemId < ITEM_HM01 + NUM_HIDDEN_MACHINES; itemId++)
    {
        if (ItemIdToBattleMoveId(itemId) == move)
            return CheckBagHasItem(itemId, 1) && CanMonLearnTMHM(mon, itemId - ITEM_TM01);
    }
    return FALSE;
}

void Comfort_SetLastRepel(u16 itemId)
{
    gSaveBlock2Ptr->comfort.lastRepel = itemId;
}

// Called by a script. Sets VAR_0x8004 to the Repel to use next, or to ITEM_NONE.
// Prefers the kind that was used last, then the cheapest one
void Comfort_FindNextRepel(void)
{
    static const u16 sRepels[] = {ITEM_REPEL, ITEM_SUPER_REPEL, ITEM_MAX_REPEL};
    u16 lastRepel = gSaveBlock2Ptr->comfort.lastRepel;
    u32 i;

    gSpecialVar_0x8004 = ITEM_NONE;
    if (!Comfort_IsOn(COMFORT_REPEL_PROMPT))
        return;

    if (lastRepel != ITEM_NONE && CheckBagHasItem(lastRepel, 1))
    {
        gSpecialVar_0x8004 = lastRepel;
        return;
    }
    for (i = 0; i < ARRAY_COUNT(sRepels); i++)
    {
        if (CheckBagHasItem(sRepels[i], 1))
        {
            gSpecialVar_0x8004 = sRepels[i];
            return;
        }
    }
}

// Called by a script. Uses the Repel in VAR_0x8004
void Comfort_UseNextRepel(void)
{
    RemoveBagItem(gSpecialVar_0x8004, 1);
    VarSet(VAR_REPEL_STEP_COUNT, GetItemHoldEffectParam(gSpecialVar_0x8004));
    Comfort_SetLastRepel(gSpecialVar_0x8004);
}
