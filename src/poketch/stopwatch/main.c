#include "nitro/nitro.h"

#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"
#include "poketch/stopwatch/graphics.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch_memory.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/timer.h"
#include "platinum/touch_screen.h"

typedef struct SavedTimerValue {
    bool isActive;
    uint32_t hours;
    uint32_t minutes;
    uint32_t seconds;
    uint32_t subseconds;
    uint64_t startTimestamp;
    uint64_t pauseTimestamp;
} SavedTimerValue;

typedef struct PoketchStopwatch {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint8_t previousTask;
    uint8_t buttonState;
    uint16_t resetSequenceTimer;
    uint32_t appID;
    uint64_t startTimestamp;
    uint64_t pauseTimestamp;
    TimerState timerState;
    SavedTimerValue savedTimerValue;
    PoketchButtonManager *buttonManager;
    PoketchStopwatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchStopwatch;

typedef bool (*StateFunc)(PoketchStopwatch *);

enum StopwatchTask {
    STATE_LOAD_APP = 0,
    STATE_INACTIVE_TIMER,
    STATE_ACTIVE_TIMER,
    STATE_BUTTON_HELD,
    STATE_RESET_TIMER,
    STATE_SHUTDOWN
};

void Stopwatch_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchStopwatch *appData, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchStopwatch *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchStopwatch *appData, enum StopwatchTask newState);

static bool State_LoadApp(PoketchStopwatch *appData);

static bool State_InactiveTimer(PoketchStopwatch *appData);

static bool State_ActiveTimer(PoketchStopwatch *appData);

static bool State_HoldingButton(PoketchStopwatch *appData);

static bool State_ResetSequence(PoketchStopwatch *appData);

static bool State_UnloadApp(PoketchStopwatch *appData);

static bool RegisterButtonCallback(PoketchStopwatch *appData);

static void FreeButtonManager(PoketchStopwatch *appData);

static void ButtonChanged(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void ResetTimer(PoketchStopwatch *appData);

static void StartTimer(PoketchStopwatch *appData);

static void PauseTimer(PoketchStopwatch *appData);

static void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState);

void Stopwatch_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchStopwatch *stopwatch = Heap_Alloc(sizeof(PoketchStopwatch));

    if (stopwatch != nullptr) {
        if (Init(stopwatch, bgConfig, appID)) {
            stopwatch->poketchSys = poketchSys;

            if (SysTask_Start(Task_Main, stopwatch, 1) != nullptr) {
                *appData = stopwatch;
                return true;
            }
        } else {
            Heap_Free(stopwatch);
            stopwatch = nullptr;
        }
    }

    return false;
}

static bool Init(PoketchStopwatch *appData, BgConfig *bgConfig, uint32_t appID) {
    appData->appID = appID;

    if (PoketchMemory_Read32(appID, &(appData->savedTimerValue), sizeof(appData->savedTimerValue))) {
        appData->startTimestamp = appData->savedTimerValue.startTimestamp;
        appData->pauseTimestamp = appData->savedTimerValue.pauseTimestamp;
        appData->timerState.hours = appData->savedTimerValue.hours;
        appData->timerState.minutes = appData->savedTimerValue.minutes;
        appData->timerState.seconds = appData->savedTimerValue.seconds;
        appData->timerState.subseconds = appData->savedTimerValue.subseconds;
        appData->timerState.isActive = appData->savedTimerValue.isActive;

        if (appData->timerState.isActive) {
            appData->timerState.buttonSequence = 2;
        } else {
            appData->timerState.buttonSequence = 0;
        }
    } else {
        ResetTimer(appData);
        appData->timerState.buttonSequence = 0;
    }

    if (PoketchStopwatchGraphics_New(&appData->graphics, &appData->timerState, bgConfig)) {
        appData->state = STOPWATCH_GRAPHICS_INIT;
        appData->subState = 0;
        appData->previousTask = appData->state;
        appData->shouldExit = false;

        if (RegisterButtonCallback(appData)) {
            return true;
        }
    }

    return false;
}

static void Free(PoketchStopwatch *appData) {
    appData->savedTimerValue.startTimestamp = appData->startTimestamp;
    appData->savedTimerValue.pauseTimestamp = appData->pauseTimestamp;
    appData->savedTimerValue.hours = appData->timerState.hours;
    appData->savedTimerValue.minutes = appData->timerState.minutes;
    appData->savedTimerValue.seconds = appData->timerState.seconds;
    appData->savedTimerValue.subseconds = appData->timerState.subseconds;
    appData->savedTimerValue.isActive = appData->timerState.isActive;

    PoketchMemory_Write32(appData->appID, &(appData->savedTimerValue), sizeof(appData->savedTimerValue));

    FreeButtonManager(appData);
    PoketchStopwatchGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_InactiveTimer,
        State_ActiveTimer,
        State_HoldingButton,
        State_ResetSequence,
        State_UnloadApp
    };

    PoketchStopwatch *stopwatch = appData;

    if (stopwatch->state < NELEMS(stateFuncs)) {
        if (stopwatch->shouldExit && (stopwatch->state != STATE_SHUTDOWN)) {
            ChangeState(stopwatch, STATE_SHUTDOWN);
            stopwatch->shouldExit = false;
        }

        PoketechSystem_UpdateButtonManager(stopwatch->poketchSys, stopwatch->buttonManager);
        CalcTimerValues(stopwatch, &stopwatch->timerState);

        if (stateFuncs[stopwatch->state](stopwatch)) {
            PoketchSystem *ps = stopwatch->poketchSys;
            Free(stopwatch);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchStopwatch *) appData)->shouldExit = true;
}

static void ChangeState(PoketchStopwatch *appData, enum StopwatchTask taskID) {
    appData->previousTask = appData->state;

    if (appData->shouldExit == false) {
        appData->state = taskID;
    } else {
        appData->state = STATE_SHUTDOWN;
        appData->shouldExit = false;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchStopwatch *appData) {
    switch (appData->subState) {
        case 0:
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchStopwatchGraphics_TaskIsNotActive(appData->graphics, STOPWATCH_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);

                if (appData->timerState.isActive) {
                    ChangeState(appData, STATE_ACTIVE_TIMER);
                } else {
                    ChangeState(appData, STATE_INACTIVE_TIMER);
                }
            }
            break;
    }

    return false;
}

static bool State_InactiveTimer(PoketchStopwatch *appData) {
    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                appData->timerState.buttonSequence = 1;
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                appData->subState++;
            }
            break;
        case 1:
            switch (appData->buttonState) {
                case BUTTON_MANAGER_STATE_DRAGGING:
                    appData->timerState.buttonSequence = 0;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    appData->subState--;
                    break;
                case BUTTON_MANAGER_STATE_TAP:
                    appData->timerState.buttonSequence = 2;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    StartTimer(appData);
                    ChangeState(appData, STATE_ACTIVE_TIMER);
                    break;
                case BUTTON_MANAGER_STATE_TIMER0:
                    appData->timerState.buttonSequence = 3;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    ChangeState(appData, STATE_BUTTON_HELD);
                    break;
            }
            break;
    }

    return false;
}

static bool State_ActiveTimer(PoketchStopwatch *appData) {
    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                appData->timerState.buttonSequence = 1;
                PauseTimer(appData);
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                appData->subState++;
            }
            break;
        case 1:
            switch (appData->buttonState) {
                case BUTTON_MANAGER_STATE_DRAGGING:
                    appData->timerState.buttonSequence = 0;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    ChangeState(appData, STATE_INACTIVE_TIMER);
                    break;
                case BUTTON_MANAGER_STATE_TAP:
                    appData->timerState.buttonSequence = 0;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    ChangeState(appData, STATE_INACTIVE_TIMER);
                    break;
                case BUTTON_MANAGER_STATE_TIMER0:
                    appData->timerState.buttonSequence = 3;
                    PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                    ChangeState(appData, STATE_BUTTON_HELD);
                    break;
            }
            break;
    }

    return false;
}

static bool State_HoldingButton(PoketchStopwatch *appData) {
    switch (appData->buttonState) {
        case BUTTON_MANAGER_STATE_TAP:
            if (appData->previousTask == STATE_INACTIVE_TIMER) {
                StartTimer(appData);
                appData->timerState.buttonSequence = 2;
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                ChangeState(appData, STATE_ACTIVE_TIMER);
                break;
            }
        case BUTTON_MANAGER_STATE_DRAGGING:
            appData->timerState.buttonSequence = 0;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_INACTIVE_TIMER);
            break;
        case BUTTON_MANAGER_STATE_TIMER1:
            appData->timerState.buttonSequence = 4;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_RESET_TIMER);
            break;
    }

    return false;
}

static bool State_ResetSequence(PoketchStopwatch *appData) {
    switch (appData->subState) {
        case 0:
            appData->resetSequenceTimer = 0;
            appData->subState++;
        case 1:
            if (++appData->resetSequenceTimer >= 90) {
                appData->timerState.buttonSequence = 5;
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                appData->resetSequenceTimer = 0;
                appData->subState++;
            }
            break;
        case 2:
            if (++appData->resetSequenceTimer >= 60) {
                appData->timerState.buttonSequence = 6;
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                ResetTimer(appData);
                appData->resetSequenceTimer = 0;
                appData->subState++;
            }
            break;
        case 3:
            if (PoketchStopwatchGraphics_TaskIsNotActive(appData->graphics, STOPWATCH_GRAPHICS_UPDATE)) {
                appData->timerState.buttonSequence = 0;
                PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
                ChangeState(appData, STATE_INACTIVE_TIMER);
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchStopwatch *appData) {
    switch (appData->subState) {
        case 0:
            appData->timerState.buttonSequence = 7;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchStopwatchGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static bool RegisterButtonCallback(PoketchStopwatch *appData) {
    static const TouchScreenHitTable buttonHitBox[] = {
        {.circle = {.code = TOUCHSCREEN_USE_CIRCLE, .x = 112, .y = 112, .r = 39}},
    };

    appData->buttonManager = PoketchButtonManager_New(buttonHitBox, NELEMS(buttonHitBox), ButtonChanged, appData);

    if (appData->buttonManager != nullptr) {
        PoketchButtonManager_SetButtonTimer(appData->buttonManager, 0, 0, 15);
        PoketchButtonManager_SetButtonTimer(appData->buttonManager, 0, 1, 75);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        return true;
    }

    return false;
}

static void FreeButtonManager(PoketchStopwatch *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
}

static void ButtonChanged(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchStopwatch *stopwatch = appData;
    stopwatch->buttonState = buttonState;
}

static void ResetTimer(PoketchStopwatch *appData) {
    appData->timerState.isActive = false;
    appData->timerState.isReset = true;
    appData->timerState.subseconds = 0;
    appData->timerState.seconds = 0;
    appData->timerState.minutes = 0;
    appData->timerState.hours = 0;
    appData->startTimestamp = 0;
    appData->pauseTimestamp = 0;
}

static void StartTimer(PoketchStopwatch *appData) {
    if (appData->startTimestamp) {
        appData->startTimestamp += Timer_GetCurrentTimestamp() - appData->pauseTimestamp;
    } else {
        appData->startTimestamp = Timer_GetCurrentTimestamp();
    }

    appData->timerState.isActive = true;
    appData->timerState.isReset = false;
}

static void PauseTimer(PoketchStopwatch *appData) {
    appData->pauseTimestamp = Timer_GetCurrentTimestamp();
    appData->timerState.isActive = false;
}

static void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState) {
    if (timerState->isActive) {
        uint64_t remainingTime, milliseconds, elapsedTime;

        elapsedTime = Timer_GetCurrentTimestamp() - appData->startTimestamp;

        const uint64_t numer1 = Timer_TicksToMilliSeconds(elapsedTime);
        const uint64_t denom1 = 1000;

        remainingTime = (numer1 / denom1);
        milliseconds = (numer1 % denom1);

        timerState->subseconds = (milliseconds / 10);

        const uint64_t numer3 = remainingTime;
        const uint64_t denom3 = 60;

        remainingTime = (numer3 / denom3);
        timerState->seconds = (numer3 % denom3);

        const uint64_t numer4 = remainingTime;
        const uint64_t denom4 = 60;

        remainingTime = (numer4 / denom4);
        timerState->minutes = (numer4 % denom4);

        if (remainingTime >= 24) {
            remainingTime = (remainingTime % 24);
        }

        timerState->hours = remainingTime;
    }
}
