#include "global.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fldeff.h"
#include "mirage_tower.h"
#include "palette.h"
#include "party_menu.h"
#include "rng_hud.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "wild_encounter.h"
#include "constants/field_effects.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Task data
#define tTimer        data[0]
#define tIsFromMenu   data[1]
#define TASK_ARG_PRESS 2 // Advances at the press of A in the start menu, takes up data[2] and data[3]

static void FieldCallback_SweetScent(void);
static void StartSweetScentFieldEffect(void);
static u8 CreateSweetScentTask(void);
static void TrySweetScentEncounter(u8 taskId);
static void FailSweetScentEncounter(u8 taskId);

bool8 SetUpFieldMove_SweetScent(void)
{
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_SweetScent;
    return TRUE;
}

static void FieldCallback_SweetScent(void)
{
    FieldEffectStart(FLDEFF_SWEET_SCENT);
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
}

bool8 FldEff_SweetScent(void)
{
    u8 taskId;

    SetWeatherScreenFadeOut();
    taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)StartSweetScentFieldEffect >> 16;
    gTasks[taskId].data[9] = (u32)StartSweetScentFieldEffect;
    return FALSE;
}

// From the start menu, without a Pokémon that uses it
void StartSweetScentWithoutMon(void)
{
    u8 taskId;

    SetWeatherScreenFadeOut();
    taskId = CreateSweetScentTask();
    gTasks[taskId].tIsFromMenu = TRUE;
    SetWordTaskArg(taskId, TASK_ARG_PRESS, RngHud_GetPressAdvances());
}

static void StartSweetScentFieldEffect(void)
{
    CreateSweetScentTask();
    FieldEffectActiveListRemove(FLDEFF_SWEET_SCENT);
}

static u8 CreateSweetScentTask(void)
{
    u8 taskId;

    PlaySE(SE_M_SWEET_SCENT);
    CpuFastCopy(gPlttBufferUnfaded, gPaletteDecompressionBuffer, PLTT_SIZE);
    CpuFastCopy(gPlttBufferFaded, gPlttBufferUnfaded, PLTT_SIZE);
    BeginNormalPaletteFade(~(1 << (gSprites[GetPlayerAvatarSpriteId()].oam.paletteNum + 16)), 4, 0, 8, RGB_RED);
    taskId = CreateTask(TrySweetScentEncounter, 0);
    gTasks[taskId].tTimer = 0;
    return taskId;
}

// Closing the menu sometimes takes a frame longer. To always get the same Pokémon for the same press of A,
// the end depends on the advances since then. This is a bit longer than the effect takes.
static bool32 IsWaitingForAdvances(u8 taskId)
{
    u32 press;

    if (!gTasks[taskId].tIsFromMenu)
        return FALSE;
    press = GetWordTaskArg(taskId, TASK_ARG_PRESS);
    if (RngHud_GetAdvances() - press < SWEET_SCENT_DELAY)
        return TRUE;
    // A press during the effect doesn't count
    RngHud_SetPressAdvances(press);
    return FALSE;
}

static void TrySweetScentEncounter(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        ClearMirageTowerPulseBlendEffect();
        BlendPalettes(0x00000040, 8, RGB_RED);
        if (gTasks[taskId].tTimer == 64)
        {
            if (IsWaitingForAdvances(taskId))
                return;
            gTasks[taskId].tTimer = 0;
            if (SweetScentWildEncounter() == TRUE)
            {
                DestroyTask(taskId);
            }
            else
            {
                gTasks[taskId].func = FailSweetScentEncounter;
                BeginNormalPaletteFade(~(1 << (gSprites[GetPlayerAvatarSpriteId()].oam.paletteNum + 16)), 4, 8, 0, RGB_RED);
                TryStartMirageTowerPulseBlendEffect();
            }
        }
        else
        {
            gTasks[taskId].tTimer++;
        }
    }
}

static void FailSweetScentEncounter(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CpuFastCopy(gPaletteDecompressionBuffer, gPlttBufferUnfaded, PLTT_SIZE);
        SetWeatherPalStateIdle();
        ScriptContext_SetupScript(EventScript_FailSweetScent);
        DestroyTask(taskId);
    }
}
