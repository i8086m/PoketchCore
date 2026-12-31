#include "nitro/nitro.h"

#include "poketch/digital_watch/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/rtc.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchDigitalWatch {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint8_t unused_0;
    uint8_t unused_1;
    uint8_t hour;
    uint8_t minute;
    uint8_t backlightChange;
    uint8_t unused_2[8];
    PoketchButtonManager *buttonManager;
    DigitalWatchData watchData;
    PoketchDigitalWatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchDigitalWatch;

typedef bool (*StateFunc)(PoketchDigitalWatch *);

enum DigitalWatchState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void DaycareChecker_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchDigitalWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchDigitalWatch *appData);

static void Exit(void *appData);

static void ChangeState(PoketchDigitalWatch *appData, enum DigitalWatchState newState);

static void Task_Main(SysTask *task, void *taskManager);

static bool State_LoadApp(PoketchDigitalWatch *appData);

static bool State_UpdateApp(PoketchDigitalWatch *appData);

static bool State_UnloadApp(PoketchDigitalWatch *appData);

static void ToggleBacklight(uint32_t btnNumber, uint32_t buttonState, uint32_t touchState, void *appDataIn);

void DigitalWatch_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchDigitalWatch *digitalWatch = Heap_Alloc(sizeof(PoketchDigitalWatch));

    if (digitalWatch != nullptr) {
        if (Init(digitalWatch, poketchSys, bgConfig, appID)
            && SysTask_Start(Task_Main, digitalWatch, 1)) {
            *appData = digitalWatch;
            return true;
        }

        Heap_Free(digitalWatch);
    }

    return false;
}

static bool Init(PoketchDigitalWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sButtonHitTable[] = {
        {.rect = {.top = POKETCH_SCREEN_MIN_Y, .bottom = POKETCH_SCREEN_MAX_Y, .left = POKETCH_SCREEN_MIN_X, .right = POKETCH_SCREEN_MAX_X}}
    };

    if (PoketchDigitalWatchGraphics_New(&appData->graphics, &appData->watchData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->unused_0 = 1;
        appData->backlightChange = false;
        appData->watchData.backlightActive = false;

        RTC_GetCurrentTime(&appData->watchData.time);

        if (appData->watchData.time.hour >= 24) {
            appData->watchData.time.hour %= 24;
        }

        if (appData->watchData.time.minute >= 60) {
            appData->watchData.time.hour %= 60;
            appData->watchData.time.minute %= 60;
        }

        appData->minute = appData->watchData.time.minute;
        appData->hour = appData->watchData.time.hour;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitTable, NELEMS(sButtonHitTable), ToggleBacklight, appData);

        if (appData->buttonManager == nullptr) {
            return false;
        }

        appData->poketchSys = poketchSys;
        return true;
    }

    return false;
}

static void Free(PoketchDigitalWatch *appData) {
    PoketchDigitalWatchGraphics_Free(appData->graphics);
    PoketchButtonManager_Free(appData->buttonManager);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *callbackData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchDigitalWatch *appData = callbackData;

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
    ((PoketchDigitalWatch *) appData)->shouldExit = true;
}

static void ToggleBacklight(uint32_t btnNumber, uint32_t buttonState, uint32_t touchState, void *appDataIn) {
    PoketchDigitalWatch *appData = appDataIn;

    switch (touchState) {
        case BUTTON_TOUCH_PRESSED:
            appData->watchData.backlightActive = true;
            appData->backlightChange = true;
            break;
        case BUTTON_TOUCH_RELEASED:
            appData->watchData.backlightActive = false;
            appData->backlightChange = true;
            break;
    }
}

static void ChangeState(PoketchDigitalWatch *appData, enum DigitalWatchState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchDigitalWatch *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDigitalWatchGraphics_StartTask(appData->graphics, DIGITAL_WATCH_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchDigitalWatchGraphics_TaskIsNotActive(appData->graphics, DIGITAL_WATCH_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchDigitalWatch *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (appData->backlightChange) {
        appData->backlightChange = false;
        PoketchDigitalWatchGraphics_StartTask(appData->graphics, DIGITAL_WATCH_GRAPHICS_TOGGLE_BACKLIGHT);
    }

    if (PoketchDigitalWatchGraphics_TaskIsNotActive(appData->graphics, DIGITAL_WATCH_GRAPHICS_UPDATE_DIGITS)) {
        appData->minute = appData->watchData.time.minute;
        appData->hour = appData->watchData.time.hour;
        RTC_GetCurrentTime(&appData->watchData.time);

        if ((appData->minute != appData->watchData.time.minute) || (appData->hour != appData->watchData.time.hour)) {
            PoketchDigitalWatchGraphics_StartTask(appData->graphics, DIGITAL_WATCH_GRAPHICS_UPDATE_DIGITS);
        }
    }

    return false;
}

static bool State_UnloadApp(PoketchDigitalWatch *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDigitalWatchGraphics_StartTask(appData->graphics, DIGITAL_WATCH_GRAPHICS_FREE);
            appData->subState++;
            break;

        case 1:
            if (PoketchDigitalWatchGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }

            break;
    }

    return false;
}
