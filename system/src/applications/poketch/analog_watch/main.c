#include <nitro.h>

#include "applications/poketch/analog_watch/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchAnalogWatch {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint8_t unused[2];
    uint8_t lastUpdateMinute;
    uint8_t brightnessChangePending;
    uint32_t unused2[2];
    PoketchButtonManager *buttonManager;
    AnalogWatchData watchData;
    AnalogWatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchAnalogWatch;

typedef bool (*StateFunc)(PoketchAnalogWatch *);

enum AnalogWatchState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchAnalogWatch *appData);

static void Exit(void *appData);

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *taskMan);

static void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState);

static bool State_LoadApp(PoketchAnalogWatch *appData);

static bool State_UpdateApp(PoketchAnalogWatch *appData);

static bool State_UnloadApp(PoketchAnalogWatch *appData);

static void NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchAnalogWatch *analogWatch = Heap_Alloc(sizeof(PoketchAnalogWatch));

    if (analogWatch != NULL) {
        if (Init(analogWatch, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, analogWatch, 1) != NULL) {
                *appData = analogWatch;
                return TRUE;
            }
        }

        Heap_Free(analogWatch);
    }

    return FALSE;
}

static bool Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sScreenHitBox[] = {
        {.rect = {.top = POKETCH_SCREEN_MIN_Y, .bottom = POKETCH_SCREEN_MAX_Y, .left = POKETCH_SCREEN_MIN_X, .right = POKETCH_SCREEN_MAX_X}}
    };

    if (PoketchAnalogWatch_New(&appData->graphics, &appData->watchData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->unused[0] = 1;
        appData->brightnessChangePending = FALSE;
        appData->watchData.isBright = FALSE;

        RTC_GetCurrentTime(&appData->watchData.time);

        if (appData->watchData.time.hour >= 24) {
            appData->watchData.time.hour %= 24;
        }

        if (appData->watchData.time.minute >= 60) {
            appData->watchData.time.hour %= 60;
        }

        appData->lastUpdateMinute = appData->watchData.time.minute;
        appData->buttonManager = PoketchButtonManager_New(sScreenHitBox, NELEMS(sScreenHitBox), TouchCallback, appData);

        if (appData->buttonManager == NULL) {
            return FALSE;
        }

        appData->poketchSys = poketchSys;
        return TRUE;
    }

    return FALSE;
}

static void Free(PoketchAnalogWatch *appData) {
    PoketchAnalogWatchGraphics_Free(appData->graphics);
    PoketchButtonManager_Free(appData->buttonManager);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *taskMan) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchAnalogWatch *appData = taskMan;

    if (appData->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(appData->poketchSys, appData->buttonManager);

        if (stateFuncs[appData->state](appData)) {
            PoketchSystem *ps = appData->poketchSys;
            Free(appData);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchAnalogWatch *) appData)->shouldExit = TRUE;
}

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchAnalogWatch *analogWatch = appData;

    switch (touchState) {
        case BUTTON_TOUCH_PRESSED:
            analogWatch->watchData.isBright = TRUE;
            analogWatch->brightnessChangePending = TRUE;
            break;
        case BUTTON_TOUCH_RELEASED:
            analogWatch->watchData.isBright = FALSE;
            analogWatch->brightnessChangePending = TRUE;
            break;
    }
}

static void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState) {
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchAnalogWatch *appData) {
    switch (appData->subState) {
        case 0:
            PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchAnalogWatchGraphics_TaskIsNotActive(appData->graphics, ANALOG_WATCH_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE);
            }
            break;
    }

    return FALSE;
}

static bool State_UpdateApp(PoketchAnalogWatch *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->brightnessChangePending) {
        appData->brightnessChangePending = FALSE;
        PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_BRIGHTNESS);
    }

    if (PoketchAnalogWatchGraphics_TaskIsNotActive(appData->graphics, ANALOG_WATCH_GRAPHICS_TIME)) {
        appData->lastUpdateMinute = appData->watchData.time.minute;
        RTC_GetCurrentTime(&appData->watchData.time);

        if (appData->lastUpdateMinute != appData->watchData.time.minute) {
            PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_TIME);
        }
    }

    return FALSE;
}

static bool State_UnloadApp(PoketchAnalogWatch *appData) {
    switch (appData->subState) {
        case 0:
            PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchAnalogWatchGraphics_NoActiveTasks(appData->graphics)) {
                return TRUE;
            }

            break;
    }

    return FALSE;
}
