#include "global.h"
#include "m4a.h"
#include "main.h"
#include "rng_id.h"
#include "rng_menu.h"
#include "rng_text.h"
#include "rng_timer.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/songs.h"

#define SIGNAL_COUNT 8
#define FLASH_LENGTH 8

// At least half a second is between two signals, even if other things in the game use up advances
#define MIN_SIGNAL_DISTANCE 30

// The music gets quieter during the countdown, so that the signals stand out
#define BGM_VOLUME_LOW    64
#define BGM_VOLUME_NORMAL 256

// Anything longer than 2 seconds had another reason
#define MAX_REACTION 120

#define ROUND_LENGTH (RNG_SIGNAL_INTERVAL * (SIGNAL_COUNT + 1))
#define ROUND_PAUSE  60

#define ROW_TRAINING_INFO    3
#define ROW_TRAINING_SIGNALS 7
#define ROW_TRAINING_LAST    11
#define ROW_TRAINING_AVERAGE 13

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
static const u8 sText_MenuHelp[] = _("A:AUTO/MANUAL START:TRAIN SELECT:FORGET");
static const u8 sText_TrainingTitle[] = _("REACTION TRAINING");
static const u8 sText_TrainingInfo[] = _("PRESS A WHEN THE SOUND CHANGES");
static const u8 sText_TrainingHelp[] = _("A:PRESS  B:BACK");
static const u8 sText_Last[] = _("LAST TIME");
static const u8 sText_Average[] = _("AVERAGE  ");
static const u8 sText_NotCounted[] = _("NOT COUNTED");

void RngTimer_Update(bool32 hasTarget, s32 remaining)
{
    u32 signals = 0;

    if (sFlashTimer != 0)
        sFlashTimer--;

    if (hasTarget && remaining > 0)
        signals = min((remaining + RNG_SIGNAL_INTERVAL - 1) / RNG_SIGNAL_INTERVAL, SIGNAL_COUNT);

    if (hasTarget && signals < sSignalsLeft && signals != 0)
    {
        // The final signal has to be on time, so rather leave out the one before it
        if (remaining < MIN_SIGNAL_DISTANCE)
            sSignalsLeft = signals;
        // Wait
        else if (gMain.vblankCounter1 - sLastSignalTime < MIN_SIGNAL_DISTANCE)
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

    if (sIsBgmQuiet && (!hasTarget || remaining < -RNG_SIGNAL_INTERVAL || signals == SIGNAL_COUNT))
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

static struct RngReaction *GetData(void)
{
    struct RngKept *kept = RngId_GetKept();

    if (!kept->hasReaction)
    {
        kept->reaction = gSaveBlock1Ptr->rngTarget.reaction;
        kept->hasReaction = TRUE;
    }
    return &kept->reaction;
}

void RngTimer_CopyToSave(void)
{
    gSaveBlock1Ptr->rngTarget.reaction = *GetData();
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

static u8 *AddReactionTime(u8 *dest, s32 reaction)
{
    *dest++ = (reaction < 0) ? CHAR_HYPHEN : CHAR_PLUS;
    // One advance is 16.74 milliseconds
    dest = RngText_AddDecimal(dest, abs(reaction) * 1674 / 100, 4);
    return RngText_AddString(dest, sText_Ms);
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
    sFinalSignalTime = gMain.vblankCounter1 + ROUND_LENGTH + pause;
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

static void DrawTrainingSignals(void)
{
    u8 text[SIGNAL_COUNT * 2 + 2];
    u8 *end = text;
    u32 i;

    *end++ = CHAR_SPACE;
    for (i = 0; i < SIGNAL_COUNT; i++)
    {
        *end++ = (i < SIGNAL_COUNT - sSignalsLeft) ? CHAR_PLUS : CHAR_HYPHEN;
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
    // To see the effect of the training
    GetData()->isManual = FALSE;
    StartRound(0);
    RngMenu_ClearPage();
    RngMenu_DrawRow(RNG_MENU_ROW_STATUS, sText_TrainingTitle, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(ROW_TRAINING_INFO, sText_TrainingInfo, RNG_MENU_COLOR_TEXT);
    RngMenu_DrawRow(RNG_MENU_ROW_HELP, sText_TrainingHelp, RNG_MENU_COLOR_DISABLED);
    DrawTraining(0, FALSE);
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

    RngTimer_Update(TRUE, remaining);
    DrawTrainingSignals();

    // Presses during the pause belong to no signal
    if (JOY_NEW(A_BUTTON) && !sHasPressed && remaining < ROUND_LENGTH)
    {
        RngTimer_AddReaction(-remaining);
        DrawTraining(-remaining, TRUE);
        sHasPressed = TRUE;
    }
    if (remaining < -MAX_REACTION || (sHasPressed && remaining < -RNG_SIGNAL_INTERVAL))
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
