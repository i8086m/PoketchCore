#include "nitro/nitro.h"

#include "poketch/pedometer/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchPedometer {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    PedometerData pedometerData;
    PedometerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    Poketch *poketch;
} PoketchPedometer;

typedef bool (*StateFunc)(PoketchPedometer *);

enum PedometerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void Pedometer_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchPedometer *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchPedometer *appData, enum PedometerState newState);

static bool State_LoadApp(PoketchPedometer *appData);

static bool State_UpdateApp(PoketchPedometer *appData);

static bool State_UnloadApp(PoketchPedometer *appData);

void Pedometer_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchPedometer *pedometer = Heap_Alloc(sizeof(PoketchPedometer));

    if (pedometer != nullptr) {
        if (Init(pedometer, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, pedometer, 1) != nullptr) {
                *appData = pedometer;
                return true;
            }
        }

        Heap_Free(pedometer);
    }

    return false;
}

static bool Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect buttonHitBox[] = {
        {.rect = {.top = 100, .bottom = 156, .left = 82, .right = 146}},
    };

    appData->poketchSys = poketchSys;
    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->pedometerData.buttonPosition = PEDOMETER_BUTTON_UNPRESSED;
    appData->pedometerData.steps = Poketch_StepCount(appData->poketch);

    if (PoketchPedometerGraphics_New(&appData->graphics, &appData->pedometerData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(buttonHitBox, NELEMS(buttonHitBox), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        return true;
    }

    return false;
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchPedometer *pedometer = appData;

    if (buttonID == 0) {
        pedometer->buttonState = buttonState;
    }
}

static void Free(PoketchPedometer *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchPedometerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchPedometer *pedometer = appData;

    if (pedometer->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(pedometer->poketchSys, pedometer->buttonManager);

        if (stateFuncs[pedometer->state](pedometer)) {
            PoketchSystem *ps = pedometer->poketchSys;
            Free(pedometer);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchPedometer *) appData)->shouldExit = true;
}

static void ChangeState(PoketchPedometer *appData, enum PedometerState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchPedometer *appData) {
    switch (appData->subState) {
        case 0:
            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchPedometerGraphics_TaskIsNotActive(appData->graphics, PEDOMETER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchPedometer *appData) {
    PedometerData *pedometerData = &appData->pedometerData;

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                pedometerData->buttonPosition = PEDOMETER_BUTTON_PRESSED;
                PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState++;
                break;
            }

            if (PoketchSystem_PedometerUpdated(appData->poketchSys)) {
                pedometerData->steps = Poketch_StepCount(appData->poketch);
                PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_VALUE);
                break;
            }
            break;
        case 1:
            if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
                pedometerData->buttonPosition = PEDOMETER_BUTTON_UNPRESSED;

                PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState = 0;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
                pedometerData->buttonPosition = PEDOMETER_BUTTON_UNPRESSED;
                pedometerData->steps = 0;

                Poketch_SetStepCount(appData->poketch, 0);

                PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);
                PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_VALUE);

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState = 0;
                break;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchPedometer *appData) {
    switch (appData->subState) {
        case 0:
            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchPedometerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
