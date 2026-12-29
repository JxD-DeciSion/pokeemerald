#include "global.h"
#include "malloc.h"
#include "overworld.h"
#include "pokemon.h"
#include "region_map.h"
#include "rng_hud.h"
#include "rng_id.h"
#include "rng_log.h"
#include "rng_plan.h"
#include "rng_search.h"
#include "rng_seeds.h"
#include "rng_text.h"
#include "starter_choose.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/characters.h"
#include "constants/maps.h"

// If more are found, only the ones with the highest IVs stay
#define MAX_MONS 1024

#define ADVANCES_PER_MINUTE 3584

#define DEFAULT_MIN_IV_SUM 150
#define DEFAULT_TIME       3

// Lines on which the search has to stop so that the frame can still be finished in time
#define SEARCH_END_LINE   125
#define SEARCH_LAST_LINE  159

#define NO_MON 0xFFFF

struct PlanMon
{
    u32 advances;
    u32 personality;
    u16 species;
    u8 level;
    u8 ivSum;
    u8 ivs[NUM_STATS];
    u16 idGroup; // The TID and SID that make it shiny have this XOR, without the lowest bits
};

struct PlanGroup
{
    u16 first; // In the order
    u16 count;
};

struct Plan
{
    struct PlanMon mons[MAX_MONS];
    u16 order[MAX_MONS];
    struct PlanGroup groups[MAX_MONS];
    struct RngResult result;
    u16 monCount;
    u16 groupCount;
    u16 lastMon;       // Added most recently
    u16 page;
    u16 groupPage;     // To go back to
    u16 openGroup;
    bool8 isGroupOpen;
    bool8 isFinished;
    u32 limit;
};

static EWRAM_DATA struct Plan *sPlan = NULL;
static EWRAM_DATA u8 sSort = 0;

static const u16 sMinutes[] = {5, 10, 20, 30, 60, 120, 300};

struct FloorName
{
    u16 map;
    u8 name[8];
};

// Many places have the same name. The others only get a number.
static const struct FloorName sFloorNames[] =
{
    {MAP_GRANITE_CAVE_1F, _("1F")},
    {MAP_GRANITE_CAVE_B1F, _("B1F")},
    {MAP_GRANITE_CAVE_B2F, _("B2F")},
    {MAP_MT_PYRE_1F, _("1F")},
    {MAP_MT_PYRE_2F, _("2F")},
    {MAP_MT_PYRE_3F, _("3F")},
    {MAP_MT_PYRE_4F, _("4F")},
    {MAP_MT_PYRE_5F, _("5F")},
    {MAP_MT_PYRE_6F, _("6F")},
    {MAP_VICTORY_ROAD_1F, _("1F")},
    {MAP_VICTORY_ROAD_B1F, _("B1F")},
    {MAP_VICTORY_ROAD_B2F, _("B2F")},
    {MAP_METEOR_FALLS_1F_1R, _("1F 1")},
    {MAP_METEOR_FALLS_1F_2R, _("1F 2")},
    {MAP_METEOR_FALLS_B1F_1R, _("B1F 1")},
    {MAP_METEOR_FALLS_B1F_2R, _("B1F 2")},
    {MAP_SKY_PILLAR_1F, _("1F")},
    {MAP_SKY_PILLAR_3F, _("3F")},
    {MAP_SKY_PILLAR_5F, _("5F")},
    {MAP_MAGMA_HIDEOUT_1F, _("1F")},
    {MAP_MAGMA_HIDEOUT_2F_1R, _("2F 1")},
    {MAP_MAGMA_HIDEOUT_2F_2R, _("2F 2")},
    {MAP_MAGMA_HIDEOUT_2F_3R, _("2F 3")},
    {MAP_MAGMA_HIDEOUT_3F_1R, _("3F 1")},
    {MAP_MAGMA_HIDEOUT_3F_2R, _("3F 2")},
    {MAP_MAGMA_HIDEOUT_3F_3R, _("3F 3")},
    {MAP_MAGMA_HIDEOUT_4F, _("4F")},
    {MAP_MIRAGE_TOWER_1F, _("1F")},
    {MAP_MIRAGE_TOWER_2F, _("2F")},
    {MAP_MIRAGE_TOWER_3F, _("3F")},
    {MAP_MIRAGE_TOWER_4F, _("4F")},
    {MAP_ARTISAN_CAVE_1F, _("1F")},
    {MAP_ARTISAN_CAVE_B1F, _("B1F")},
};

void RngPlan_ResetSettings(void)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();

    memset(settings, 0, sizeof(*settings));
    settings->filter.type = RNG_TYPE_STARTER;
    settings->filter.species = GetStarterPokemon(0);
    settings->filter.fromReset = TRUE;
    settings->minIvSum = DEFAULT_MIN_IV_SUM;
    settings->time = DEFAULT_TIME;
    settings->isSet = TRUE;
}

u32 RngPlan_GetMinutes(void)
{
    return sMinutes[RngPlan_GetSettings()->time];
}

void RngPlan_ChangeMinutes(s32 change)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();

    settings->time = (settings->time + ARRAY_COUNT(sMinutes) + change) % ARRAY_COUNT(sMinutes);
}

void RngPlan_SetSeed(u32 seed, u32 advances)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();

    settings->seed = seed;
    while (settings->time < ARRAY_COUNT(sMinutes) - 1 && RngPlan_GetMinutes() * ADVANCES_PER_MINUTE < advances)
        settings->time++;
}

static u32 GetPlaceMap(u32 type, u32 place)
{
    if (type == RNG_TYPE_STATIC)
        return RngSearch_GetStaticEntry(place)->map;
    return gWildMonHeaders[place].mapGroup << 8 | gWildMonHeaders[place].mapNum;
}

static u32 GetPlaceCount(u32 type)
{
    u32 count = 0;

    if (type == RNG_TYPE_STATIC)
    {
        while (RngSearch_GetStaticEntry(count) != NULL)
            count++;
    }
    else if (RngSearch_IsTypeWild(type))
    {
        while (gWildMonHeaders[count].mapGroup != MAP_GROUP(MAP_UNDEFINED))
            count++;
    }
    return count;
}

static bool32 IsPlaceUseful(u32 type, u32 place)
{
    u32 i;

    if (type != RNG_TYPE_STATIC)
    {
        // Altering Cave has more than one table, but only the first one can be reached
        return GetHeaderWildMons(place, type) != NULL
            && (place == 0 || GetPlaceMap(type, place) != GetPlaceMap(type, place - 1));
    }
    // Some can be met in more than one place
    for (i = 0; i < place; i++)
    {
        const struct RngStaticMon *mon = RngSearch_GetStaticEntry(place);
        const struct RngStaticMon *other = RngSearch_GetStaticEntry(i);

        if (mon->species == other->species && mon->level == other->level)
            return FALSE;
    }
    return TRUE;
}

static void SelectPlace(u32 place, s32 change)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();
    u32 type = settings->filter.type;
    u32 count = GetPlaceCount(type);

    if (count == 0)
        return;
    while (!IsPlaceUseful(type, place))
        place = (place + count + change) % count;
    settings->place = place;
    settings->filter.species = (type == RNG_TYPE_STATIC) ? RngSearch_GetStaticEntry(place)->species : SPECIES_NONE;
}

void RngPlan_ChangePlace(s32 change)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();
    u32 count = GetPlaceCount(settings->filter.type);

    if (count != 0)
        SelectPlace((settings->place + count + change) % count, change);
}

void RngPlan_ChangeType(s32 change)
{
    struct RngPlanSettings *settings = RngPlan_GetSettings();
    struct RngFilter *filter = &settings->filter;
    bool32 wasWild = RngSearch_IsTypeWild(filter->type);

    do
    {
        filter->type = (filter->type + RNG_TYPE_COUNT + change) % RNG_TYPE_COUNT;
    } while (filter->type == RNG_TYPE_EGG || filter->type == RNG_TYPE_EGG_IVS); // They need the parents

    if (filter->type == RNG_TYPE_STARTER)
        filter->species = GetStarterPokemon(0);
    else // Stay in the same place if possible
        SelectPlace((wasWild && RngSearch_IsTypeWild(filter->type)) ? settings->place : 0, 1);
}

static u32 GetPlaceSection(u32 type, u32 place)
{
    u32 map = GetPlaceMap(type, place);

    return Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->regionMapSectionId;
}

u8 *RngPlan_AddPlaceName(u8 *dest)
{
    const struct RngPlanSettings *settings = RngPlan_GetSettings();
    u32 type = settings->filter.type;
    u32 section, map, i;
    u32 number = 0;
    u32 count = 0;

    if (type == RNG_TYPE_STARTER)
        return dest;

    section = GetPlaceSection(type, settings->place);
    dest = GetMapName(dest, section, 0);
    *dest++ = CHAR_SPACE;
    if (type == RNG_TYPE_STATIC)
        return dest;

    map = GetPlaceMap(type, settings->place);
    for (i = 0; i < ARRAY_COUNT(sFloorNames); i++)
    {
        if (sFloorNames[i].map == map)
            return RngText_AddString(dest, sFloorNames[i].name);
    }
    for (i = 0; i < GetPlaceCount(type); i++)
    {
        if (IsPlaceUseful(type, i) && GetPlaceSection(type, i) == section)
        {
            count++;
            if (i <= settings->place)
                number++;
        }
    }
    if (count > 1)
    {
        dest = RngText_AddDecimal(dest, number, 1);
        dest[-1] = CHAR_SLASH;
        dest = RngText_AddDecimal(dest, count, 1);
    }
    return dest;
}

u32 RngPlan_Start(void)
{
    const struct RngPlanSettings *settings = RngPlan_GetSettings();
    u32 status = RngSearch_StartPlan(&settings->filter, &settings->extra, settings->place, settings->minIvSum, settings->seed);

    if (status != RNG_SEARCH_OK)
        return status;

    if (sPlan == NULL)
        sPlan = Alloc(sizeof(*sPlan));
    sPlan->monCount = 0;
    sPlan->groupCount = 0;
    sPlan->lastMon = NO_MON;
    sPlan->page = 0;
    sPlan->isGroupOpen = FALSE;
    sPlan->isFinished = FALSE;
    sPlan->limit = RngPlan_GetMinutes() * ADVANCES_PER_MINUTE;
    return RNG_SEARCH_OK;
}

void RngPlan_Stop(void)
{
    if (sPlan != NULL)
        Free(sPlan);
    sPlan = NULL;
}

static struct PlanMon *GetPlaceForMon(const struct RngResult *result, u32 ivSum)
{
    struct PlanMon *last = &sPlan->mons[sPlan->lastMon];
    u32 lowest, i;

    // More than one encounter can lead to the same Pokémon, so they follow each other
    if (sPlan->lastMon != NO_MON && last->personality == result->personality)
        return (result->advances < last->advances) ? last : NULL;

    if (sPlan->monCount < MAX_MONS)
    {
        sPlan->lastMon = sPlan->monCount++;
        return &sPlan->mons[sPlan->lastMon];
    }

    lowest = 0;
    for (i = 1; i < MAX_MONS; i++)
    {
        // The latest one of those, because an early one is better
        if (sPlan->mons[i].ivSum < sPlan->mons[lowest].ivSum
         || (sPlan->mons[i].ivSum == sPlan->mons[lowest].ivSum && sPlan->mons[i].advances > sPlan->mons[lowest].advances))
            lowest = i;
    }
    RngSearch_SetMinIvSum(sPlan->mons[lowest].ivSum + 1);
    if (ivSum <= sPlan->mons[lowest].ivSum)
        return NULL;
    sPlan->lastMon = lowest;
    return &sPlan->mons[lowest];
}

static void AddMon(const struct RngResult *result)
{
    struct PlanMon *mon;
    u32 ivSum = 0;
    u32 i;

    if (result->advances > sPlan->limit)
        return;

    for (i = 0; i < NUM_STATS; i++)
        ivSum += result->ivs[i];
    mon = GetPlaceForMon(result, ivSum);
    if (mon == NULL)
        return;

    mon->advances = result->advances;
    mon->personality = result->personality;
    mon->species = result->species;
    mon->level = result->level;
    mon->ivSum = ivSum;
    memcpy(mon->ivs, result->ivs, NUM_STATS);
    mon->idGroup = (HIHALF(result->personality) ^ LOHALF(result->personality)) / RNG_PLAN_IDS_PER_GROUP;
}

static bool32 IsMonBefore(u32 index, u32 otherIndex)
{
    const struct PlanMon *mon = &sPlan->mons[index];
    const struct PlanMon *other = &sPlan->mons[otherIndex];

    if (mon->idGroup != other->idGroup)
        return mon->idGroup < other->idGroup;
    // The order of an open group doesn't depend on the order of the groups
    if (!sPlan->isGroupOpen && sSort != RNG_PLAN_SORT_ADVANCES && mon->ivSum != other->ivSum)
        return mon->ivSum > other->ivSum;
    return mon->advances < other->advances;
}

static bool32 IsGroupBefore(const struct PlanGroup *group, const struct PlanGroup *other)
{
    const struct PlanMon *mon = &sPlan->mons[sPlan->order[group->first]];
    const struct PlanMon *otherMon = &sPlan->mons[sPlan->order[other->first]];

    if (sSort == RNG_PLAN_SORT_COUNT && group->count != other->count)
        return group->count > other->count;
    if (sSort != RNG_PLAN_SORT_ADVANCES && mon->ivSum != otherMon->ivSum)
        return mon->ivSum > otherMon->ivSum;
    return mon->advances < otherMon->advances;
}

static void SortMons(u32 first, u32 count)
{
    u16 *order = &sPlan->order[first];
    u32 gap, i, j;

    for (gap = count / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < count; i++)
        {
            u32 current = order[i];

            for (j = i; j >= gap && IsMonBefore(current, order[j - gap]); j -= gap)
                order[j] = order[j - gap];
            order[j] = current;
        }
    }
}

static void SortGroups(void)
{
    struct PlanGroup *groups = sPlan->groups;
    u32 count = sPlan->groupCount;
    u32 gap, i, j;

    for (gap = count / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < count; i++)
        {
            struct PlanGroup current = groups[i];

            for (j = i; j >= gap && IsGroupBefore(&current, &groups[j - gap]); j -= gap)
                groups[j] = groups[j - gap];
            groups[j] = current;
        }
    }
}

static void MakeGroups(void)
{
    u32 i;

    for (i = 0; i < sPlan->monCount; i++)
        sPlan->order[i] = i;
    SortMons(0, sPlan->monCount);

    sPlan->groupCount = 0;
    for (i = 0; i < sPlan->monCount; i++)
    {
        if (i == 0 || sPlan->mons[sPlan->order[i]].idGroup != sPlan->mons[sPlan->order[i - 1]].idGroup)
        {
            sPlan->groups[sPlan->groupCount].first = i;
            sPlan->groups[sPlan->groupCount++].count = 0;
        }
        sPlan->groups[sPlan->groupCount - 1].count++;
    }
    SortGroups();
}

bool32 RngPlan_Run(void)
{
    u32 line, i;

    if (sPlan->isFinished)
        return FALSE;

    do
    {
        RngSearch_Run();
        for (i = 0; i < RngSearch_GetResultCount(); i++)
            AddMon(RngSearch_GetResult(i));
        RngSearch_ClearResults();
        if (RngSearch_GetProgress() > sPlan->limit)
        {
            sPlan->isFinished = TRUE;
            MakeGroups();
            return FALSE;
        }
        line = REG_VCOUNT;
    } while (line < SEARCH_END_LINE || line > SEARCH_LAST_LINE);

    return TRUE;
}

u32 RngPlan_GetSort(void)
{
    return sSort;
}

void RngPlan_ChangeSort(void)
{
    sSort = (sSort + 1) % RNG_PLAN_SORT_MODES;
    sPlan->page = 0;
    MakeGroups();
}

static u32 GetIndexInList(u32 index)
{
    return sPlan->page * RNG_PLAN_PAGE_SIZE + index;
}

void RngPlan_OpenGroup(u32 index)
{
    const struct PlanGroup *group;

    sPlan->openGroup = GetIndexInList(index);
    sPlan->groupPage = sPlan->page;
    sPlan->page = 0;
    sPlan->isGroupOpen = TRUE;
    group = &sPlan->groups[sPlan->openGroup];
    SortMons(group->first, group->count);
}

void RngPlan_CloseGroup(void)
{
    const struct PlanGroup *group = &sPlan->groups[sPlan->openGroup];

    sPlan->isGroupOpen = FALSE;
    sPlan->page = sPlan->groupPage;
    SortMons(group->first, group->count);
}

bool32 RngPlan_IsGroupOpen(void)
{
    return sPlan->isGroupOpen;
}

static u32 GetListSize(void)
{
    return sPlan->isGroupOpen ? sPlan->groups[sPlan->openGroup].count : sPlan->groupCount;
}

u32 RngPlan_GetPage(void)
{
    return sPlan->page;
}

u32 RngPlan_GetPageCount(void)
{
    return (GetListSize() + RNG_PLAN_PAGE_SIZE - 1) / RNG_PLAN_PAGE_SIZE;
}

void RngPlan_ChangePage(s32 change)
{
    u32 count = RngPlan_GetPageCount();

    if (count != 0)
        sPlan->page = (sPlan->page + count + change) % count;
}

u32 RngPlan_GetResultCount(void)
{
    return min(GetListSize() - sPlan->page * RNG_PLAN_PAGE_SIZE, RNG_PLAN_PAGE_SIZE);
}

static const struct PlanMon *GetMon(u32 index)
{
    index = GetIndexInList(index);
    if (sPlan->isGroupOpen)
        index += sPlan->groups[sPlan->openGroup].first;
    else
        index = sPlan->groups[index].first;
    return &sPlan->mons[sPlan->order[index]];
}

const struct RngResult *RngPlan_GetResult(u32 index)
{
    const struct PlanMon *mon = GetMon(index);
    struct RngResult *result = &sPlan->result;

    result->advances = mon->advances;
    result->personality = mon->personality;
    result->species = mon->species;
    result->level = mon->level;
    result->isShiny = FALSE;
    memcpy(result->ivs, mon->ivs, NUM_STATS);
    return result;
}

u32 RngPlan_GetGroupSize(u32 index)
{
    return sPlan->groups[GetIndexInList(index)].count;
}

u16 RngPlan_GetFirstSid(u32 index, u32 tid)
{
    return (GetMon(index)->idGroup ^ (tid / RNG_PLAN_IDS_PER_GROUP)) * RNG_PLAN_IDS_PER_GROUP;
}

static void PlanMonForList(const struct PlanMon *mon)
{
    const struct RngPlanSettings *settings = RngPlan_GetSettings();
    struct RngPlannedShinies *planned = RngId_GetPlannedShinies();
    struct RngListedTarget *target = &planned->targets[planned->count];
    u32 map;

    planned->personalities[planned->count++] = mon->personality;
    target->advances = mon->advances;
    target->seed = planned->seed;
    target->species = mon->species;
    target->type = settings->filter.type;
    target->nature = GetNatureFromPersonality(mon->personality);
    target->isShiny = TRUE;
    map = (target->type == RNG_TYPE_STARTER) ? MAP_ROUTE101 : GetPlaceMap(target->type, settings->place);
    target->mapGroup = map >> 8;
    target->mapNum = map & 0xFF;
}

void RngPlan_Choose(u32 index)
{
    struct RngIdFilter *filter = RngId_GetFilter();
    const struct PlanMon *chosen = GetMon(index);
    const struct PlanGroup *group = &sPlan->groups[sPlan->openGroup];
    struct RngPlannedShinies *planned = RngId_GetPlannedShinies();
    u32 i;

    filter->pid = chosen->personality;
    filter->hasPid = TRUE;
    filter->hasSid = FALSE;

    planned->count = 0;
    planned->seed = RngPlan_GetSettings()->seed;
    PlanMonForList(chosen);
    for (i = 0; i < group->count && planned->count < RNG_TARGET_LIST_SIZE; i++)
    {
        const struct PlanMon *mon = &sPlan->mons[sPlan->order[group->first + i]];

        if (mon != chosen)
            PlanMonForList(mon);
    }
}

// The seed that belongs to what the player was aiming for, or 0
static u32 GetSeedForNewGame(u32 trainerId)
{
    const struct RngPlannedShinies *planned = RngId_GetPlannedShinies();
    const struct RngIdFilter *filter = RngId_GetFilter();
    u32 match = 0;
    u32 i;

    // Also after missing the SID, because the player has chosen the seed.
    // The plan is over once another PID was entered.
    if (planned->count != 0 && filter->hasPid && filter->pid == planned->personalities[0])
        return planned->seed;

    // The IDs can also be entered without choosing a Pokémon, for example after turning off the game
    for (i = 0; i < RNG_SEEDS_COUNT; i++)
    {
        u32 personality = RngSeeds_GetPersonality(i);

        if (!IsShinyOtIdPersonality(trainerId, personality))
            continue;
        if (filter->hasPid && filter->pid == personality)
            return RngSeeds_GetSeed(i);
        if (match == 0)
            match = RngSeeds_GetSeed(i);
    }
    return match;
}

void RngPlan_StartNewGame(u32 trainerId)
{
    const struct RngPlannedShinies *planned = RngId_GetPlannedShinies();
    u32 i;

    if (!RngId_IsClockMode())
        RngId_SetStartSeed(GetSeedForNewGame(trainerId));
    else if (planned->seed == 0) // The clock only gives the other ones now and then, but never 0 for sure
        return;

    for (i = 0; i < planned->count; i++)
    {
        if (IsShinyOtIdPersonality(trainerId, planned->personalities[i]))
            RngList_Add(&planned->targets[i]);
    }
}
