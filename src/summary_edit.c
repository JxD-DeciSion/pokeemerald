#include "global.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "comfort.h"
#include "event_data.h"
#include "field_specials.h"
#include "item.h"
#include "main.h"
#include "move_relearner.h"
#include "naming_screen.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "string_util.h"
#include "summary_edit.h"
#include "tv.h"
#include "union_room.h"
#include "constants/battle_frontier.h"
#include "constants/items.h"

// What the summary screen can change with COMFORT_EDIT_POKEMON. All of this
// leaves the summary screen and opens it again on the same page afterwards

static EWRAM_DATA MainCallback sExitCallback = NULL; // Of the summary screen
static EWRAM_DATA u8 sPage = 0;
static EWRAM_DATA u8 sPartyId = 0;

bool32 SummaryEdit_IsAllowed(void)
{
    return Comfort_IsOn(COMFORT_EDIT_POKEMON)
        && !InUnionRoom()
        && !InBattlePike()
        && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE;
}

// The same rules as those of the Name Rater
bool32 SummaryEdit_CanRename(u8 partyId)
{
    if (GetMonData(&gPlayerParty[partyId], MON_DATA_IS_EGG))
        return FALSE;

    gSpecialVar_0x8004 = partyId;
    IsMonOTIDNotPlayers();
    return !gSpecialVar_Result && !MonOTNameNotPlayer();
}

void SummaryEdit_SetReturn(MainCallback callback, u8 page)
{
    sExitCallback = callback;
    sPage = page;
}

static void ReopenSummaryScreen(void)
{
    ShowEditableSummaryScreen(sPartyId, sPage, sExitCallback);
}

static void CB2_SetNickname(void)
{
    SetMonData(&gPlayerParty[sPartyId], MON_DATA_NICKNAME, gStringVar2);
    ReopenSummaryScreen();
}

void CB2_SummaryEdit_Rename(void)
{
    struct Pokemon *mon;

    sPartyId = gLastViewedMonIndex;
    mon = &gPlayerParty[sPartyId];
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    DoNamingScreen(NAMING_SCREEN_NICKNAME, gStringVar2, GetMonData(mon, MON_DATA_SPECIES), GetMonGender(mon), GetMonData(mon, MON_DATA_PERSONALITY), CB2_SetNickname);
}

// Like the Move Relearner, this costs a Heart Scale. NULL if it's possible
const u8 *SummaryEdit_GetCantRememberText(u8 partyId)
{
    static const u8 sText_NothingToRemember[] = _("There are no moves to remember.");
    static const u8 sText_NoHeartScale[] = _("This takes a HEART SCALE.");

    if (GetNumberOfRelearnableMoves(&gPlayerParty[partyId]) == 0)
        return sText_NothingToRemember;
    if (!CheckBagHasItem(ITEM_HEART_SCALE, 1))
        return sText_NoHeartScale;
    return NULL;
}

static void CB2_AfterRemembering(void)
{
    if (gSpecialVar_0x8004)
        RemoveBagItem(ITEM_HEART_SCALE, 1);
    ReopenSummaryScreen();
}

void CB2_SummaryEdit_Remember(void)
{
    sPartyId = gLastViewedMonIndex;
    ShowMoveRelearner(sPartyId, CB2_AfterRemembering);
}

// The same rules as those of the Move Deleter. NULL if it's possible
const u8 *SummaryEdit_GetCantForgetText(u8 partyId, u8 moveSlot)
{
    static const u8 sText_OnlyMove[] = _("This is its only move.");
    static const u8 sText_LastSurf[] = _("Nobody else knows SURF.");

    gSpecialVar_0x8004 = partyId;
    gSpecialVar_0x8005 = moveSlot;
    GetNumMovesSelectedMonHas();
    if (gSpecialVar_Result == 1)
        return sText_OnlyMove;
    IsLastMonThatKnowsSurf();
    if (gSpecialVar_Result)
        return sText_LastSurf;
    return NULL;
}

void SummaryEdit_Forget(u8 partyId, u8 moveSlot)
{
    gSpecialVar_0x8004 = partyId;
    gSpecialVar_0x8005 = moveSlot;
    MoveDeleterForgetMove();
}

void CB2_SummaryEdit_Reopen(void)
{
    sPartyId = gLastViewedMonIndex;
    ReopenSummaryScreen();
}
