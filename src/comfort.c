#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_main.h"
#include "comfort.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "nuzlocke.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "string_util.h"
#include "util.h"
#include "constants/abilities.h"
#include "constants/battle_move_effects.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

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

#define EFFECT_UNKNOWN 0xFF

// In quarters of the normal damage. Only uses what the player can know: Abilities
// count if all Pokémon of the species have them. Not for moves without a fixed type
static u32 GetMoveEffect(u16 move, u8 target)
{
    u8 type = gBattleMoves[move].type;
    u8 *types = gBattleMons[target].types;
    const u8 *abilities = gSpeciesInfo[gBattleMons[target].species].abilities;
    u32 multiplier = 4;
    u32 i;

    if (abilities[0] == ABILITY_LEVITATE && (abilities[1] == ABILITY_NONE || abilities[1] == ABILITY_LEVITATE)
     && type == TYPE_GROUND)
        return 0;

    for (i = 0; TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE; i += 3)
    {
        if (TYPE_EFFECT_ATK_TYPE(i) == TYPE_FORESIGHT)
        {
            // The immunities of Ghost follow
            if (gBattleMons[target].status2 & STATUS2_FORESIGHT)
                break;
            continue;
        }
        if (TYPE_EFFECT_ATK_TYPE(i) != type)
            continue;
        if (TYPE_EFFECT_DEF_TYPE(i) == types[0])
            multiplier = multiplier * TYPE_EFFECT_MULTIPLIER(i) / TYPE_MUL_NORMAL;
        if (TYPE_EFFECT_DEF_TYPE(i) == types[1] && types[0] != types[1])
            multiplier = multiplier * TYPE_EFFECT_MULTIPLIER(i) / TYPE_MUL_NORMAL;
    }

    if (abilities[0] == ABILITY_WONDER_GUARD && multiplier <= 4)
        return 0;

    switch (gBattleMoves[move].effect)
    {
    // The damage doesn't depend on the type, but it can still have no effect
    case EFFECT_BIDE:
    case EFFECT_OHKO:
    case EFFECT_SUPER_FANG:
    case EFFECT_DRAGON_RAGE:
    case EFFECT_LEVEL_DAMAGE:
    case EFFECT_PSYWAVE:
    case EFFECT_COUNTER:
    case EFFECT_MIRROR_COAT:
    case EFFECT_SONICBOOM:
    case EFFECT_ENDEAVOR:
        return (multiplier == 0) ? 0 : EFFECT_UNKNOWN;
    case EFFECT_HIDDEN_POWER:
    case EFFECT_WEATHER_BALL:
    case EFFECT_FUTURE_SIGHT:
    case EFFECT_BEAT_UP:
        return EFFECT_UNKNOWN;
    }
    return multiplier;
}

// How effective the move is against a Pokémon whose species the player has caught, or NULL
const u8 *Comfort_GetMoveEffectText(u16 move, u8 target)
{
    static const u8 sText_NoEffect[] = _("×0");
    static const u8 sText_Quarter[] = _("×0.25");
    static const u8 sText_Half[] = _("×0.5");
    static const u8 sText_Normal[] = _("×1");
    static const u8 sText_Double[] = _("×2");
    static const u8 sText_Quadruple[] = _("×4");

    if (!Comfort_IsOn(COMFORT_MOVE_EFFECT)
     || move == MOVE_NONE
     || gBattleMoves[move].power == 0
     || !GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[target].species), FLAG_GET_CAUGHT))
        return NULL;

    switch (GetMoveEffect(move, target))
    {
    case 0:
        return sText_NoEffect;
    case 1:
        return sText_Quarter;
    case 2:
        return sText_Half;
    case 4:
        return sText_Normal;
    case 8:
        return sText_Double;
    case 16:
        return sText_Quadruple;
    default:
        return NULL;
    }
}

// The other player has to wait just as long
static bool32 AreBattlesFast(void)
{
    return Comfort_IsOn(COMFORT_FAST_BATTLES)
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK));
}

// How long battle scripts wait after messages and between events
u32 Comfort_GetBattleWait(u32 frames)
{
    return AreBattlesFast() ? frames / 2 : frames;
}

// How many steps the HP and Exp. bars move in a frame. Usually, long bars take several seconds
u32 Comfort_GetBattleBarSteps(s32 maxValue)
{
    return AreBattlesFast() ? 3 + maxValue / 32 : 1;
}

void Comfort_SetLastBall(u16 itemId)
{
    gSaveBlock1Ptr->comfortItems.lastBall = itemId;
}

#define NO_QUICK_BALL_BATTLES (BATTLE_TYPE_DOUBLE | BATTLE_TYPE_LINK | BATTLE_TYPE_TRAINER       \
                             | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_SAFARI                     \
                             | BATTLE_TYPE_WALLY_TUTORIAL | BATTLE_TYPE_EREADER_TRAINER          \
                             | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK)

// The ball that can be thrown without opening the Bag, or ITEM_NONE. It's the last one that was
// thrown or, if there are none left, the first one in the Bag. Never the Master Ball
u16 Comfort_GetQuickBall(void)
{
    u16 lastBall = gSaveBlock1Ptr->comfortItems.lastBall;
    u32 i;

    if (!Comfort_IsOn(COMFORT_QUICK_BALL)
     || gBattleTypeFlags & NO_QUICK_BALL_BATTLES
     || Nuzlocke_IsCatchForbidden()
     || IsPlayerPartyAndPokemonStorageFull())
        return ITEM_NONE;

    if (lastBall != ITEM_NONE && lastBall != ITEM_MASTER_BALL && CheckBagHasItem(lastBall, 1))
        return lastBall;

    for (i = 0; i < gBagPockets[BALLS_POCKET].capacity; i++)
    {
        u16 itemId = gBagPockets[BALLS_POCKET].itemSlots[i].itemId;

        if (itemId != ITEM_NONE && itemId != ITEM_MASTER_BALL)
            return itemId;
    }
    return ITEM_NONE;
}

static u32 GetHighestTrainerMonLevel(u16 trainerId)
{
    const struct Trainer *trainer = &gTrainers[trainerId];
    u32 level = 0;
    u32 i;

    for (i = 0; i < trainer->partySize; i++)
    {
        switch (trainer->partyFlags)
        {
        case 0:
            level = max(level, trainer->party.NoItemDefaultMoves[i].lvl);
            break;
        case F_TRAINER_PARTY_CUSTOM_MOVESET:
            level = max(level, trainer->party.NoItemCustomMoves[i].lvl);
            break;
        case F_TRAINER_PARTY_HELD_ITEM:
            level = max(level, trainer->party.ItemDefaultMoves[i].lvl);
            break;
        case F_TRAINER_PARTY_CUSTOM_MOVESET | F_TRAINER_PARTY_HELD_ITEM:
            level = max(level, trainer->party.ItemCustomMoves[i].lvl);
            break;
        }
    }
    return level;
}

// The level of the strongest Pokémon of the next Gym Leader, then of the Champion.
// Doesn't depend on whether the option is on
u32 Comfort_GetNextLevelCap(void)
{
    static const u16 sLeaders[NUM_BADGES] =
    {
        TRAINER_ROXANNE_1,
        TRAINER_BRAWLY_1,
        TRAINER_WATTSON_1,
        TRAINER_FLANNERY_1,
        TRAINER_NORMAN_1,
        TRAINER_WINONA_1,
        TRAINER_TATE_AND_LIZA_1,
        TRAINER_JUAN_1,
    };
    u32 i;

    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        return MAX_LEVEL;

    for (i = 0; i < NUM_BADGES; i++)
    {
        if (!FlagGet(FLAG_BADGE01_GET + i))
            return GetHighestTrainerMonLevel(sLeaders[i]);
    }
    return GetHighestTrainerMonLevel(TRAINER_WALLACE);
}

static u32 GetLevelCap(void)
{
    return Comfort_IsOn(COMFORT_LEVEL_CAP) ? Comfort_GetNextLevelCap() : MAX_LEVEL;
}

bool32 Comfort_IsAtLevelCap(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_LEVEL) >= GetLevelCap();
}

// How much of the Exp. Points the Pokémon can gain without getting past the level cap
u32 Comfort_LimitExpGain(struct BoxPokemon *mon, u32 exp)
{
    u32 cap = GetLevelCap();
    u32 currentExp, maxExp;

    if (cap == MAX_LEVEL)
        return exp;

    currentExp = GetBoxMonData(mon, MON_DATA_EXP);
    maxExp = gExperienceTables[gSpeciesInfo[GetBoxMonData(mon, MON_DATA_SPECIES)].growthRate][cap];
    if (currentExp >= maxExp)
        return 0;
    return min(exp, maxExp - currentExp);
}

#define NO_EV_BATTLES (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK \
                     | BATTLE_TYPE_SAFARI | BATTLE_TYPE_WALLY_TUTORIAL                    \
                     | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL                    \
                     | BATTLE_TYPE_EREADER_TRAINER)

static u8 *AddEvYield(u8 *dest, u32 amount, const u8 *stat)
{
    static const u8 sText_Plus[] = _(" +");

    if (amount == 0)
        return dest;
    dest = StringCopy(dest, sText_Plus);
    dest = ConvertIntToDecimalStringN(dest, amount, STR_CONV_MODE_LEFT_ALIGN, 1);
    *(dest++) = CHAR_SPACE;
    return StringCopy(dest, stat);
}

// The EVs for defeating each opponent, before Macho Brace and Pokérus. Returns
// the number of opponents, or 0 if there is nothing to show
u32 Comfort_BufferEvYields(u8 *dest)
{
    static const u8 sText_Ev[] = _("EV");
    static const u8 sText_NextOpponent[] = _(" /");
    static const u8 sText_EvHp[] = _("HP");
    static const u8 sText_EvAttack[] = _("ATK");
    static const u8 sText_EvDefense[] = _("DEF");
    static const u8 sText_EvSpeed[] = _("SPEED");
    static const u8 sText_EvSpAttack[] = _("SP.ATK");
    static const u8 sText_EvSpDefense[] = _("SP.DEF");
    u32 count = 0;
    u32 i;

    if (!Comfort_IsOn(COMFORT_EV_YIELD) || gBattleTypeFlags & NO_EV_BATTLES)
        return 0;

    dest = StringCopy(dest, sText_Ev);
    for (i = 0; i < gBattlersCount; i++)
    {
        const struct SpeciesInfo *info = &gSpeciesInfo[gBattleMons[i].species];

        if (GetBattlerSide(i) != B_SIDE_OPPONENT || gAbsentBattlerFlags & gBitTable[i])
            continue;
        if (count++ != 0)
            dest = StringCopy(dest, sText_NextOpponent);
        dest = AddEvYield(dest, info->evYield_HP, sText_EvHp);
        dest = AddEvYield(dest, info->evYield_Attack, sText_EvAttack);
        dest = AddEvYield(dest, info->evYield_Defense, sText_EvDefense);
        dest = AddEvYield(dest, info->evYield_Speed, sText_EvSpeed);
        dest = AddEvYield(dest, info->evYield_SpAttack, sText_EvSpAttack);
        dest = AddEvYield(dest, info->evYield_SpDefense, sText_EvSpDefense);
    }
    return count;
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
