#include "nitro/nitro.h"

#include "poketch/kitchen_timer/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch_memory.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/timer.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define BUTTON_START             0
#define BUTTON_STOP              1
#define BUTTON_RESET             2
#define BUTTON_MINUTES_TENS_UP   3
#define BUTTON_MINUTES_ONES_UP   4
#define BUTTON_MINUTES_TENS_DOWN 5
#define BUTTON_MINUTES_ONES_DOWN 6
#define BUTTON_SECONDS_TENS_UP   7
#define BUTTON_SECONDS_ONES_UP   8
#define BUTTON_SECONDS_TENS_DOWN 9
#define BUTTON_SECONDS_ONES_DOWN 10

typedef struct KitchenTimerData {
    KitchenTimerDisplay display;
    bool buttonUnpressed[NUM_STATE_BUTTONS];
    uint64_t startTimestamp;
    uint64_t pauseTimestamp;
    uint64_t elapsedTime;
    uint64_t setSeconds;
    bool isTickingDown;
    int savedState;
} KitchenTimerData;

typedef struct PoketchKitchenTimer {
    uint8_t state;
    uint8_t subState;
    uint8_t unused;
    uint8_t shouldExit;
    uint32_t appID;
    KitchenTimerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    uint32_t pressedButton;
    uint32_t buttonState;
    uint64_t unused2[5];
    bool buttonUpdatePending;
    KitchenTimerData timer;
} PoketchKitchenTimer;

typedef bool (*StateFunc)(PoketchKitchenTimer *);

enum KitchenTimerState {
    STATE_LOAD_APP = 0,
    STATE_EDIT_TIMER,
    STATE_TIMER_RUNNING,
    STATE_TIMER_PAUSED,
    STATE_TIMER_SOUNDING,
    STATE_SOUNDING_PAUSED,
    STATE_SHUTDOWN,
};

void KitchenTimer_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchKitchenTimer *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void ResetButtonPositions(PoketchKitchenTimer *appData);

static void UpdateButtonPosition(PoketchKitchenTimer *appData, uint32_t buttonID, bool isUp);

static void UpdateButtonDir(PoketchKitchenTimer *appData, uint32_t buttonID, enum ButtonDir buttonDir);

static void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer);

static void LoadTimerData(PoketchKitchenTimer *appData);

static void InitTimerData(PoketchKitchenTimer *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchKitchenTimer *appData, enum KitchenTimerState newState);

static bool State_LoadApp(PoketchKitchenTimer *appData);

static bool State_EditTimer(PoketchKitchenTimer *appData);

static bool State_TimerRunning(PoketchKitchenTimer *appData);

static bool State_TimerPaused(PoketchKitchenTimer *appData);

static bool State_TimerSounding(PoketchKitchenTimer *appData);

static bool State_SoundingPaused(PoketchKitchenTimer *appData);

static bool State_UnloadApp(PoketchKitchenTimer *appData);

static uint64_t StartTimer(PoketchKitchenTimer *appData);

static void PauseTimer(PoketchKitchenTimer *appData);

static void ResumeTimer(PoketchKitchenTimer *appData);

static bool CheckTimerNotTickingDown(PoketchKitchenTimer *appData);

static bool UpdateElapsedTime(PoketchKitchenTimer *appData);

static void ResetTimer(PoketchKitchenTimer *appData);

static void UpdateDisplayDigits(PoketchKitchenTimer *appData, uint64_t totalSeconds);

void KitchenTimer_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchKitchenTimer *kitchenTimer = Heap_Alloc(sizeof(PoketchKitchenTimer));

    if (kitchenTimer != nullptr) {
        if (Init(kitchenTimer, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, kitchenTimer, 1) != nullptr) {
                *appData = kitchenTimer;
                return true;
            }
        }

        Heap_Free(kitchenTimer);
    }

    return false;
}

static void ResetButtonPositions(PoketchKitchenTimer *appData) {
    for (int i = 0; i < NUM_STATE_BUTTONS; i++) {
        appData->timer.buttonUnpressed[i] = true;
        appData->timer.display.buttonPressed[i] = BUTTON_UP;
    }

    appData->buttonUpdatePending = true;
}

static void UpdateButtonPosition(PoketchKitchenTimer *appData, uint32_t buttonID, bool isUp) {
    appData->timer.buttonUnpressed[buttonID] = isUp;
    appData->timer.display.buttonPressed[buttonID] = isUp ? BUTTON_UP : BUTTON_DOWN;
    appData->buttonUpdatePending = true;
}

static void UpdateButtonDir(PoketchKitchenTimer *appData, uint32_t buttonID, enum ButtonDir buttonDir) {
    if (appData->timer.buttonUnpressed[buttonID]) {
        appData->timer.display.buttonPressed[buttonID] = buttonDir;
        appData->buttonUpdatePending = true;
    }
}

static void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer) {
    timer->display.beatingHandPosition = PoketchKitchenTimerGraphics_GetBeatingHandsPosition(appData->graphics);
    PoketchMemory_Write32(appData->appID, timer, sizeof(KitchenTimerData));
}

static void LoadTimerData(PoketchKitchenTimer *appData) {
    if (PoketchMemory_Read32(appData->appID, &appData->timer, sizeof(KitchenTimerData))) {
        if (appData->timer.savedState == STATE_TIMER_RUNNING) {
            UpdateElapsedTime(appData);

            if (CheckTimerNotTickingDown(appData)) {
                appData->timer.savedState = STATE_TIMER_SOUNDING;
                appData->timer.display.editingActive = false;
                appData->timer.display.handPositions = 2;
            }
        }
    } else {
        InitTimerData(appData);
    }
}

static void InitTimerData(PoketchKitchenTimer *appData) {
    appData->timer.savedState = STATE_EDIT_TIMER;
    appData->timer.display.minutesTensDigit = 0;
    appData->timer.display.minutesOnesDigit = 0;
    appData->timer.display.secondsTensDigit = 0;
    appData->timer.display.secondsOnesDigit = 0;
    appData->timer.display.editingActive = true;
    appData->timer.display.handPositions = 0;
    appData->timer.display.beatingHandPosition = 0;

    ResetButtonPositions(appData);
    UpdateButtonPosition(appData, BUTTON_STOP, false);
}

static bool Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sButtonHitboxes[] = {
        [BUTTON_START] = {.rect = {.top = 144, .bottom = 176, .left = 16, .right = 80}},
        [BUTTON_STOP] = {.rect = {.top = 144, .bottom = 176, .left = 80, .right = 144}},
        [BUTTON_RESET] = {.rect = {.top = 144, .bottom = 176, .left = 144, .right = 208}},
        [BUTTON_MINUTES_TENS_UP] = {.rect = {.top = 80, .bottom = 96, .left = 72, .right = 88}},
        [BUTTON_MINUTES_ONES_UP] = {.rect = {.top = 80, .bottom = 96, .left = 88, .right = 104}},
        [BUTTON_MINUTES_TENS_DOWN] = {.rect = {.top = 128, .bottom = 144, .left = 72, .right = 88}},
        [BUTTON_MINUTES_ONES_DOWN] = {.rect = {.top = 128, .bottom = 144, .left = 88, .right = 104}},
        [BUTTON_SECONDS_TENS_UP] = {.rect = {.top = 80, .bottom = 96, .left = 120, .right = 136}},
        [BUTTON_SECONDS_ONES_UP] = {.rect = {.top = 80, .bottom = 96, .left = 136, .right = 152}},
        [BUTTON_SECONDS_TENS_DOWN] = {.rect = {.top = 128, .bottom = 144, .left = 120, .right = 136}},
        [BUTTON_SECONDS_ONES_DOWN] = {.rect = {.top = 128, .bottom = 144, .left = 136, .right = 152}}
    };

    appData->appID = appID;
    LoadTimerData(appData);

    if (PoketchKitchenTimerGraphics_New(&appData->graphics, &appData->timer.display, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitboxes, NELEMS(sButtonHitboxes), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_MINUTES_TENS_UP, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_MINUTES_TENS_DOWN, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_MINUTES_ONES_UP, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_MINUTES_ONES_DOWN, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_SECONDS_TENS_UP, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_SECONDS_TENS_DOWN, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_SECONDS_ONES_UP, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, BUTTON_SECONDS_ONES_DOWN, 4);

        appData->poketchSys = poketchSys;
        return true;
    }

    return false;
}

static void Free(PoketchKitchenTimer *appData) {
    SaveTimerData(appData, &appData->timer);
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchKitchenTimerGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchKitchenTimer *kitchenTimer = appData;

    kitchenTimer->pressedButton = buttonID;
    kitchenTimer->buttonState = buttonState;

    if (buttonID < BUTTON_MINUTES_TENS_UP) {
        if (buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            UpdateButtonDir(kitchenTimer, buttonID, BUTTON_DOWN);
        } else if (buttonState == BUTTON_MANAGER_STATE_DRAGGING || buttonState == BUTTON_MANAGER_STATE_TAP) {
            UpdateButtonDir(kitchenTimer, buttonID, BUTTON_UP);
        }
    }
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EditTimer,
        State_TimerRunning,
        State_TimerPaused,
        State_TimerSounding,
        State_SoundingPaused,
        State_UnloadApp
    };

    PoketchKitchenTimer *kitchenTimer = appData;

    if (kitchenTimer->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(kitchenTimer->poketchSys, kitchenTimer->buttonManager);

        if (kitchenTimer->buttonUpdatePending) {
            PoketchKitchenTimerGraphics_StartTask(kitchenTimer->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            kitchenTimer->buttonUpdatePending = false;
        }

        if (stateFuncs[kitchenTimer->state](kitchenTimer)) {
            PoketchSystem *ps = kitchenTimer->poketchSys;
            Free(kitchenTimer);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchKitchenTimer *) appData)->shouldExit = true;
}

static void ChangeState(PoketchKitchenTimer *appData, enum KitchenTimerState newState) {
    uint32_t oldState = appData->state;

    if (appData->shouldExit) {
        newState = STATE_SHUTDOWN;
    }

    appData->state = newState;

    if (newState != STATE_LOAD_APP && newState != STATE_SHUTDOWN) {
        appData->timer.savedState = oldState;
    }

    switch (newState) {
        case STATE_EDIT_TIMER:
            appData->timer.display.editingActive = true;
            appData->timer.display.handPositions = 0;
            break;
        case STATE_TIMER_RUNNING:
            appData->timer.display.editingActive = false;
            appData->timer.display.handPositions = 1;
            break;
        case STATE_TIMER_PAUSED:
            appData->timer.display.editingActive = false;
            appData->timer.display.handPositions = 1;
            break;
        case STATE_TIMER_SOUNDING:
            appData->timer.display.editingActive = false;
            appData->timer.display.handPositions = 2;
            break;
        case STATE_SOUNDING_PAUSED:
            appData->timer.display.editingActive = false;
            appData->timer.display.handPositions = 3;
            break;
        case STATE_SHUTDOWN:
            appData->timer.savedState = oldState;
            break;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchKitchenTimer *appData) {
    switch (appData->subState) {
        case 0:
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchKitchenTimerGraphics_TaskIsNotActive(appData->graphics, KITCHEN_TIMER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, appData->timer.savedState);
            }
            break;
    }

    return false;
}

static bool State_EditTimer(PoketchKitchenTimer *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (!PoketchKitchenTimerGraphics_NoActiveTasks(appData->graphics)) {
        return false;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton <= BUTTON_RESET) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
            case BUTTON_RESET:
                ResetTimer(appData);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                break;
            case BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);

                if (StartTimer(appData)) {
                    UpdateButtonPosition(appData, BUTTON_START, false);
                    UpdateButtonPosition(appData, BUTTON_STOP, true);
                    PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_START_TIMER);
                    ChangeState(appData, STATE_TIMER_RUNNING);
                }
                break;
            case BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
        }

        return false;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH || appData->buttonState == BUTTON_MANAGER_STATE_REPEAT) {
        KitchenTimerDisplay *display = &appData->timer.display;

        switch (appData->pressedButton) {
            case BUTTON_MINUTES_TENS_UP:
                if (++display->minutesTensDigit > 9) {
                    display->minutesTensDigit = 0;
                }
                break;
            case BUTTON_MINUTES_ONES_UP:
                if (++display->minutesOnesDigit > 9) {
                    display->minutesOnesDigit = 0;
                }
                break;
            case BUTTON_MINUTES_TENS_DOWN:
                if (--display->minutesTensDigit < 0) {
                    display->minutesTensDigit = 9;
                }
                break;
            case BUTTON_MINUTES_ONES_DOWN:
                if (--display->minutesOnesDigit < 0) {
                    display->minutesOnesDigit = 9;
                }
                break;
            case BUTTON_SECONDS_TENS_UP:
                if (++display->secondsTensDigit > 5) {
                    display->secondsTensDigit = 0;
                }
                break;
            case BUTTON_SECONDS_ONES_UP:
                if (++display->secondsOnesDigit > 9) {
                    display->secondsOnesDigit = 0;
                }
                break;
            case BUTTON_SECONDS_TENS_DOWN:
                if (--display->secondsTensDigit < 0) {
                    display->secondsTensDigit = 5;
                }
                break;
            case BUTTON_SECONDS_ONES_DOWN:
                if (--display->secondsOnesDigit < 0) {
                    display->secondsOnesDigit = 9;
                }
                break;
        }

        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
    }

    return false;
}

static bool State_TimerRunning(PoketchKitchenTimer *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (UpdateElapsedTime(appData)) {
        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);

        if (CheckTimerNotTickingDown(appData)) {
            UpdateButtonPosition(appData, BUTTON_START, false);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS);
            ChangeState(appData, STATE_TIMER_SOUNDING);
            return false;
        }
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
            case BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                UpdateButtonPosition(appData, BUTTON_START, true);
                PauseTimer(appData);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
                ChangeState(appData, STATE_TIMER_PAUSED);
                break;
            case BUTTON_RESET:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, true);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                ResetTimer(appData);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
                ChangeState(appData, STATE_EDIT_TIMER);
                break;
        }
    }

    return false;
}

static bool State_TimerPaused(PoketchKitchenTimer *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
            case BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_STOP, true);
                UpdateButtonPosition(appData, BUTTON_START, false);
                ResumeTimer(appData);
                ChangeState(appData, STATE_TIMER_RUNNING);
                break;
            case BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case BUTTON_RESET:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, true);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                ResetTimer(appData);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
                ChangeState(appData, STATE_EDIT_TIMER);
                break;
        }
    }

    return false;
}

static bool State_TimerSounding(PoketchKitchenTimer *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
            case BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, true);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
                ChangeState(appData, STATE_SOUNDING_PAUSED);
                appData->subState++;
                break;
            case BUTTON_RESET:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, true);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
                ChangeState(appData, STATE_EDIT_TIMER);
                break;
        }
    }

    return false;
}

static bool State_SoundingPaused(PoketchKitchenTimer *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
            case BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, false);
                UpdateButtonPosition(appData, BUTTON_STOP, true);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS);
                ChangeState(appData, STATE_TIMER_SOUNDING);
                break;
            case BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case BUTTON_RESET:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                UpdateButtonPosition(appData, BUTTON_START, true);
                UpdateButtonPosition(appData, BUTTON_STOP, false);
                ResetTimer(appData);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
                ChangeState(appData, STATE_EDIT_TIMER);
                break;
        }
    }

    return false;
}

static bool State_UnloadApp(PoketchKitchenTimer *appData) {
    switch (appData->subState) {
        case 0:
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchKitchenTimerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static uint64_t StartTimer(PoketchKitchenTimer *appData) {
    KitchenTimerDisplay *display = &appData->timer.display;

    appData->timer.startTimestamp = Timer_GetCurrentTimestamp();
    appData->timer.pauseTimestamp = 0;
    appData->timer.isTickingDown = true;
    appData->timer.elapsedTime = 0;
    appData->timer.setSeconds = (display->minutesTensDigit * 10 + display->minutesOnesDigit) * 60 + (
                                    display->secondsTensDigit * 10 + display->secondsOnesDigit);

    UpdateDisplayDigits(appData, appData->timer.setSeconds);

    return appData->timer.setSeconds;
}

static void PauseTimer(PoketchKitchenTimer *appData) {
    appData->timer.isTickingDown = false;
    appData->timer.pauseTimestamp = Timer_GetCurrentTimestamp();
}

static void ResumeTimer(PoketchKitchenTimer *appData) {
    appData->timer.startTimestamp += Timer_GetCurrentTimestamp() - appData->timer.pauseTimestamp;
    appData->timer.isTickingDown = true;
}

static bool CheckTimerNotTickingDown(PoketchKitchenTimer *appData) {
    return !appData->timer.isTickingDown;
}

static bool UpdateElapsedTime(PoketchKitchenTimer *appData) {
    if (appData->timer.isTickingDown) {
        uint64_t elapsedTime = Timer_TicksToSeconds(Timer_GetCurrentTimestamp() - appData->timer.startTimestamp);

        if (elapsedTime >= appData->timer.setSeconds) {
            ResetTimer(appData);
            return true;
        } else if (elapsedTime != appData->timer.elapsedTime) {
            UpdateDisplayDigits(appData, appData->timer.setSeconds - elapsedTime);
            appData->timer.elapsedTime = elapsedTime;
            return true;
        }

        return false;
    }

    return false;
}

static void ResetTimer(PoketchKitchenTimer *appData) {
    appData->timer.isTickingDown = false;
    appData->timer.display.minutesTensDigit = 0;
    appData->timer.display.minutesOnesDigit = 0;
    appData->timer.display.secondsTensDigit = 0;
    appData->timer.display.secondsOnesDigit = 0;
}

static void UpdateDisplayDigits(PoketchKitchenTimer *appData, uint64_t totalSeconds) {
    uint32_t minutes = (totalSeconds / 60);
    uint32_t remainingSeconds = (totalSeconds % 60);


    appData->timer.display.minutesTensDigit = (minutes / 10);
    appData->timer.display.minutesOnesDigit = (minutes % 10);


    appData->timer.display.secondsTensDigit = (remainingSeconds / 10);
    appData->timer.display.secondsOnesDigit = (remainingSeconds % 10);
}
