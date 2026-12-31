#include "nitro/nitro.h"

#include "poketch/counter/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch_memory.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchCounter {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint32_t appID;
    CounterData counterData;
    CounterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
} PoketchCounter;

typedef bool (*StateFunc)(PoketchCounter *);

enum CounterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void Counter_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchCounter *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchCounter *appData, enum CounterState newState);

static bool State_LoadApp(PoketchCounter *appData);

static bool State_UpdateApp(PoketchCounter *appData);

static bool State_UnloadApp(PoketchCounter *appData);

void Counter_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchCounter *counterApp = Heap_Alloc(sizeof(PoketchCounter));

    if (counterApp != nullptr) {
        if (Init(counterApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, counterApp, 1) != nullptr) {
                *appData = counterApp;
                return true;
            }
        }
        Heap_Free(counterApp);
    }
    return false;
}

static bool Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sButtonHitBox[] = {
        {.rect = {.top = 100, .bottom = 156, .left = 82, .right = 146}},
    };

    appData->counterData.buttonPosition = COUNTER_BUTTON_UNPRESSED;

    if (PoketchMemory_Read32(appID, &appData->counterData.value, sizeof(uint32_t)) == false) {
        appData->counterData.value = 0;
    }

    appData->appID = appID;

    if (PoketchCounterGraphics_New(&appData->graphics, &appData->counterData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitBox, NELEMS(sButtonHitBox), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return true;
    }
    return false;
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchCounter *counter = appData;

    if (buttonID == 0) {
        counter->buttonState = buttonState;
    }
}

static void Free(PoketchCounter *appData) {
    PoketchMemory_Write32(appData->appID, &appData->counterData.value, sizeof(uint32_t));
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchCounterGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCounter *counter = appData;

    if (counter->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(counter->poketchSys, counter->buttonManager);

        if (stateFuncs[counter->state](counter)) {
            PoketchSystem *ps = counter->poketchSys;
            Free(counter);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchCounter *) appData)->shouldExit = true;
}

static void ChangeState(PoketchCounter *appData, enum CounterState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchCounter *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchCounterGraphics_TaskIsNotActive(appData->graphics, COUNTER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchCounter *appData) {
    CounterData *counterState = &appData->counterData;

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                counterState->buttonPosition = COUNTER_BUTTON_PRESSED;
                PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState++;
            }
            break;
        case 1:
            if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
                counterState->buttonPosition = COUNTER_BUTTON_UNPRESSED;
                PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState = 0;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
                counterState->buttonPosition = COUNTER_BUTTON_UNPRESSED;

                if (++counterState->value > 9999) {
                    counterState->value = 0;
                }

                PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
                PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_VALUE);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState = 0;
                break;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchCounter *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchCounterGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
