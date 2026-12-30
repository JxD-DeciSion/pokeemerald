#include "global.h"
#include "m4a.h"
#include "main.h"
#include "pokemon_storage_system.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/songs.h"

#define FLASH_LENGTH 8

// Before the final signal
#define DEFAULT_WARNINGS 7
#define MIN_WARNINGS     1
#define MAX_WARNINGS     15

// In advances, 60 are about a second
#define DEFAULT_INTERVAL 36
#define MIN_INTERVAL     30
#define MAX_INTERVAL     120
#define INTERVAL_STEP    3

#define MAX_SHIFT 99

// Other things in the game use up advances too, which makes the time between two signals shorter.
// With all but the shortest intervals, it still is at least half a second.
#define MAX_SHORTENING 4

// The music gets quieter during the countdown, so that the signals stand out
#define BGM_VOLUME_LOW    64
#define BGM_VOLUME_NORMAL 256

// Anything longer than 2 seconds had another reason
#define MAX_REACTION 120

#define ROUND_PAUSE 60

#define ROW_TRAINING_INFO    3
#define ROW_TRAINING_SIGNALS 7
#define ROW_TRAINING_LAST    11
#define ROW_TRAINING_AVERAGE 13
#define ROW_TRAINING_WARNINGS 15
#define ROW_TRAINING_INTERVAL 16

static EWRAM_DATA u8 sSignalsLeft = 0;
static EWRAM_DATA u8 sFlashTimer = 0;
static EWRAM_DATA u32 sLastSignalTime = 0;      // Compared to gMain.vblankCounter1
static EWRAM_DATA bool8 sIsBgmQuiet = FALSE;
static EWRAM_DATA bool8 sIsTraining = FALSE;
static EWRAM_DATA bool8 sHasPressed = FALSE;    // In this round of the training
static EWRAM_DATA u32 sFinalSignalTime = 0;     // Of the training, compared to gMain.vblankCounter1
static EWRAM_DATA void (*sReturnToMenu)(u8 taskId) = NULL;

static void Task_Training(u8 taskId);

static const u8 sText_Auto[] = _("AUTO");
static const u8 sText_Manual[] = _("MANUAL");
static const u8 sText_Ms[] = _("MS");
static const u8 sText_MenuHelp[] = _("A:AUTO/MANUAL START:SIGNAL SELECT:FORGET");
static const u8 sText_TrainingTitle[] = _("SIGNALS AND REACTION TRAINING");
static const u8 sText_TrainingInfo[] = _("PRESS A WHEN THE SOUND CHANGES");
static const u8 sText_TrainingHelp[] = _("A:PRESS  B:BACK");
static const u8 sText_Last[] = _("LAST TIME");
static const u8 sText_Average[] = _("AVERAGE  ");
static const u8 sText_Warnings[] = _("SIGNALS BEFORE ");
static const u8 sText_LeftRight[] = _("      LEFT/RIGHT");
static const u8 sText_Interval[] = _("TIME BETWEEN   ");
static const u8 sText_UpDown[] = _(" UP/DOWN");
static const u8 sText_NotCounted[] = _("NOT COUNTED");

static struct RngKept *GetKept(void)
{
    struct RngKept *kept = RngId_GetKept();

    if (!kept->hasReaction)
    {
        kept->reaction = gPokemonStoragePtr->rngTarget.reaction;
        kept->signals = gPokemonStoragePtr->rngTarget.signals;
        kept->hasReaction = TRUE;
    }
    return kept;
}

static struct RngReaction *GetData(void)
{
    return &GetKept()->reaction;
}

u32 RngTimer_GetInterval(void)
{
    u32 interval = GetKept()->signals.interval;

    if (interval < MIN_INTERVAL || interval > MAX_INTERVAL)
        return DEFAULT_INTERVAL;
    return interval;
}

static u32 GetWarnings(void)
{
    u32 warnings = GetKept()->signals.warnings;

    if (warnings < MIN_WARNINGS || warnings > MAX_WARNINGS)
        return DEFAULT_WARNINGS;
    return warnings;
}

static s32 GetRoundLength(void)
{
    return RngTimer_GetInterval() * (GetWarnings() + 2);
}

void RngTimer_Update(bool32 hasTarget, s32 remaining)
{
    s32 interval = DEFAULT_INTERVAL;
    u32 signalCount = 0;
    s32 minDistance;
    u32 signals = 0;

    if (sFlashTimer != 0)
        sFlashTimer--;

    // Without a target, the save file might not be loaded yet
    if (hasTarget)
    {
        interval = RngTimer_GetInterval();
        signalCount = GetWarnings() + 1;
    }
    minDistance = min(interval - MAX_SHORTENING, MIN_INTERVAL);

    if (hasTarget && remaining > 0)
        signals = min((remaining + interval - 1) / interval, signalCount);

    if (hasTarget && signals < sSignalsLeft && signals != 0)
    {
        // The final signal has to be on time, so rather leave out the one before it
        if (remaining < minDistance)
            sSignalsLeft = signals;
        // Wait
        else if (gMain.vblankCounter1 - sLastSignalTime < minDistance)
            signals = sSignalsLeft;
    }

    if (hasTarget && signals < sSignalsLeft)
    {
        sLastSignalTime = gMain.vblankCounter1;
        if (!sIsBgmQuiet)
        {
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, BGM_VOLUME_LOW);
            sIsBgmQuiet = TRUE;
        }
        if (signals == 0)
        {
            // Both at once, to stand out from the others
            PlaySE(SE_NOTE_C_HIGH);
            PlaySE(SE_BALL_OPEN);
        }
        else
        {
            PlaySE(SE_NOTE_C);
        }
        sFlashTimer = FLASH_LENGTH;
    }
    sSignalsLeft = signals;

    if (sIsBgmQuiet && (!hasTarget || remaining < -interval || signals == signalCount))
    {
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, BGM_VOLUME_NORMAL);
        sIsBgmQuiet = FALSE;
    }
}

u32 RngTimer_GetSignal(void)
{
    if (sFlashTimer == 0)
        return RNG_SIGNAL_NONE;
    return (sSignalsLeft == 0) ? RNG_SIGNAL_FINAL : RNG_SIGNAL_TICK;
}

bool32 RngTimer_IsTraining(void)
{
    return sIsTraining;
}

void RngTimer_CopyToSave(void)
{
    gPokemonStoragePtr->rngTarget.reaction = GetKept()->reaction;
    gPokemonStoragePtr->rngTarget.signals = GetKept()->signals;
}

s32 RngTimer_GetReaction(void)
{
    const struct RngReaction *data = GetData();
    s32 sum = 0;
    u32 i;

    if (data->isManual)
        return data->manual;
    if (data->count == 0)
        return 0;

    for (i = 0; i < data->count; i++)
        sum += data->times[i];
    return sum / data->count;
}

s32 RngTimer_GetLead(void)
{
    return RngTimer_GetReaction() - GetKept()->signals.shift;
}

u8 *RngTimer_AddShift(u8 *dest)
{
    s32 shift = GetKept()->signals.shift;

    *dest++ = (shift < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    return RngText_AddDecimal(dest, abs(shift), 2);
}

void RngTimer_ChangeShift(s32 change)
{
    s32 shift = GetKept()->signals.shift + change;

    if (abs(shift) <= MAX_SHIFT)
        GetKept()->signals.shift = shift;
    RngTimer_CopyToSave();
}

void RngTimer_AddReaction(s32 reaction)
{
    struct RngReaction *data = GetData();

    if (abs(reaction) > MAX_REACTION)
        return;

    data->times[data->next] = reaction;
    data->next = (data->next + 1) % RNG_REACTION_COUNT;
    if (data->count < RNG_REACTION_COUNT)
        data->count++;
    RngTimer_CopyToSave();
}

static u8 *AddMilliseconds(u8 *dest, u32 advances)
{
    // One advance is 16.74 milliseconds
    dest = RngText_AddDecimal(dest, advances * 1674 / 100, 4);
    return RngText_AddString(dest, sText_Ms);
}

static u8 *AddReactionTime(u8 *dest, s32 reaction)
{
    *dest++ = (reaction < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    return AddMilliseconds(dest, abs(reaction));
}

u8 *RngTimer_AddMenuValue(u8 *dest)
{
    dest = RngText_AddString(dest, GetData()->isManual ? sText_Manual : sText_Auto);
    return AddReactionTime(dest, RngTimer_GetReaction());
}

const u8 *RngTimer_GetMenuHelp(void)
{
    return sText_MenuHelp;
}

static void SetManual(s32 reaction)
{
    struct RngReaction *data = GetData();

    if (abs(reaction) <= MAX_REACTION)
        data->manual = reaction;
    data->isManual = TRUE;
}

static void StartRound(u32 pause)
{
    sFinalSignalTime = gMain.vblankCounter1 + GetRoundLength() + pause;
    sHasPressed = FALSE;
}

static void DrawTraining(s32 last, bool32 hasLast)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Last);
    if (hasLast)
        end = AddReactionTime(end, last);
    if (hasLast && abs(last) > MAX_REACTION)
        end = RngText_AddString(end, sText_NotCounted);
    *end = EOS;
    RngMenu_DrawRow(ROW_TRAINING_LAST, text, RNG_MENU_COLOR_TEXT);

    end = RngText_AddString(text, sText_Average);
    end = RngTimer_AddMenuValue(end);
    *end = EOS;
    RngMenu_DrawRow(ROW_TRAINING_AVERAGE, text, RNG_MENU_COLOR_SELECTED);
    RngMenu_CopyRows(ROW_TRAINING_LAST, ROW_TRAINING_AVERAGE - ROW_TRAINING_LAST + 1);
}

static void DrawSignalSettings(void)
{
    u8 text[RNG_TEXT_COLUMNS + 1];
    u8 *end;

    end = RngText_AddString(text, sText_Warnings);
    end = RngText_AddDecimal(end, GetWarnings(), 2);
    end = RngText_AddString(end, sText_LeftRight);
    *end = EOS;
    RngMenu_DrawRow(ROW_TRAINING_WARNINGS, text, RNG_MENU_COLOR_TEXT);

    end = RngText_AddString(text, sText_Interval);
    end = AddMilliseconds(end, RngTimer_GetInterval());
    end = RngText_AddString(end, sText_UpDown);
    *end = EOS;
    RngMenu_DrawRow(ROW_TRAINING_INTERVAL, text, RNG_MENU_COLOR_TEXT);
    RngMenu_CopyRows(ROW_TRAINING_WARNINGS, ROW_TRAINING_INTERVAL - ROW_TRAINING_WARNINGS + 1);
}

// Returns TRUE if a button for it was pressed
static bool32 ChangeSignalSettings(void)
{
    struct RngSignals *signals = &GetKept()->signals;
    s32 warnings = GetWarnings();
    s32 interval = RngTimer_GetInterval();

    if (JOY_REPEAT(DPAD_LEFT))
        warnings--;
    else if (JOY_REPEAT(DPAD_RIGHT))
        warnings++;
    else if (JOY_REPEAT(DPAD_UP))
        interval += INTERVAL_STEP;
    else if (JOY_REPEAT(DPAD_DOWN))
        interval -= INTERVAL_STEP;
    else
        return FALSE;

    if (warnings >= MIN_WARNINGS && warnings <= MAX_WARNINGS)
        signals->warnings = warnings;
    if (interval >= MIN_INTERVAL && interval <= MAX_INTERVAL)
        signals->interval = interval;
    return TRUE;
}

static void DrawTrainingSignals(void)
{
    u32 signalCount = GetWarnings() + 1;
    u8 text[(MAX_WARNINGS + 1) * 2 + 2];
    u8 *end = text;
    u32 i;

    *end++ = CHAR_SPACE;
    for (i = 0; i < signalCount; i++)
    {
        *end++ = (i < signalCount - sSignalsLeft) ? CHAR_PLUS : CHAR_HYPHEN;
        *end++ = CHAR_SPACE;
    }
    *end = EOS;
    RngMenu_DrawRow(ROW_TRAINING_SIGNALS, text, (sSignalsLeft == 0) ? RNG_MENU_COLOR_RAISED : RNG_MENU_COLOR_TEXT);
    RngMenu_CopyRows(ROW_TRAINING_SIGNALS, 1);
}

static void StartTraining(u8 taskId, void (*returnToMenu)(u8 taskId))
{
    sReturnToMenu = returnToMenu;
    sIsTraining = TRUE;
    sSignalsLeft = 0;
    StartRound(0);
    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, sText_TrainingTitle, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(ROW_TRAINING_INFO, sText_TrainingInfo, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_TrainingHelp, RNG_MENU_COLOR_DISABLED);
    DrawTraining(0, FALSE);
    DrawSignalSettings();
    CopyWindowToVram(0, COPYWIN_GFX);
    gTasks[taskId].func = Task_Training;
}

static void Task_Training(u8 taskId)
{
    s32 remaining = sFinalSignalTime - gMain.vblankCounter1;

    if (JOY_NEW(B_BUTTON))
    {
        RngTimer_Update(FALSE, 0);
        sIsTraining = FALSE;
        PlaySE(SE_SELECT);
        RngTimer_CopyToSave();
        sReturnToMenu(taskId);
        return;
    }

    if (ChangeSignalSettings())
    {
        // Start again with the new signals
        RngTimer_Update(FALSE, 0);
        StartRound(0);
        remaining = GetRoundLength();
        DrawSignalSettings();
    }

    RngTimer_Update(TRUE, remaining);
    DrawTrainingSignals();

    // Presses during the pause belong to no signal
    if (JOY_NEW(A_BUTTON) && !sHasPressed && remaining < GetRoundLength())
    {
        // To see the effect of the training
        GetData()->isManual = FALSE;
        RngTimer_AddReaction(-remaining);
        DrawTraining(-remaining, TRUE);
        sHasPressed = TRUE;
    }
    if (remaining < -MAX_REACTION || (sHasPressed && remaining < -(s32)RngTimer_GetInterval()))
        StartRound(ROUND_PAUSE);
}

bool32 RngTimer_HandleMenuInput(u8 taskId, void (*returnToMenu)(u8 taskId))
{
    struct RngReaction *data = GetData();

    if (JOY_NEW(START_BUTTON))
    {
        StartTraining(taskId, returnToMenu);
        return FALSE;
    }

    if (JOY_NEW(A_BUTTON) && data->isManual)
        data->isManual = FALSE;
    else if (JOY_NEW(A_BUTTON))
        SetManual(RngTimer_GetReaction());
    else if (JOY_REPEAT(DPAD_LEFT))
        SetManual(RngTimer_GetReaction() - 1);
    else if (JOY_REPEAT(DPAD_RIGHT))
        SetManual(RngTimer_GetReaction() + 1);
    else if (JOY_NEW(SELECT_BUTTON))
        memset(data, 0, sizeof(*data));
    else
        return FALSE;

    PlaySE(SE_SELECT);
    RngTimer_CopyToSave();
    return TRUE;
}
