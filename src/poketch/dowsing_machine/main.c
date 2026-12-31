#include "nitro/nitro.h"
#include <tgmath.h>

#include "poketch/dowsing_machine/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/game_data.h"
#include "platinum/heap.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define DOWSING_RESULT_NO_ITEMS     0
#define DOWSING_RESULT_FAR_ITEMS    1
#define DOWSING_RESULT_NEARBY_ITEMS 2

typedef struct PoketchDowsingMachine {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    DowsingMachineData dowsingData;
    DowsingMachineGraphics *graphics;
    PoketchSystem *poketchSys;
    void *unused;
} PoketchDowsingMachine;

typedef bool (*StateFunc)(PoketchDowsingMachine *);

enum DowsingMachineState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void DigitalWatch_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchDowsingMachine *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState);

static bool State_LoadApp(PoketchDowsingMachine *appData);

static bool State_UpdateApp(PoketchDowsingMachine *appData);

static bool State_UnloadApp(PoketchDowsingMachine *appData);

static bool CheckScreenTapped(PoketchDowsingMachine *appData, uint32_t *x, uint32_t *y);

static void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y);

static void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y);

void DowsingMachine_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchDowsingMachine *dowsingMachine = Heap_Alloc(sizeof(PoketchDowsingMachine));

    if (dowsingMachine != nullptr) {
        if (Init(dowsingMachine, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, dowsingMachine, 1) != nullptr) {
                *appData = dowsingMachine;
                return true;
            }
        }

        Heap_Free(dowsingMachine);
    }

    return false;
}

static bool Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    if (PoketchDowsingMachineGraphics_New(&appData->graphics, &appData->dowsingData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->unused = nullptr;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchDowsingMachine *appData) {
    if (appData->unused) {
        Heap_Free(appData->unused);
    }

    PoketchDowsingMachineGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchDowsingMachine *dowsingMachine = appData;

    if (dowsingMachine->state < NELEMS(stateFuncs)) {
        if (stateFuncs[dowsingMachine->state](dowsingMachine)) {
            PoketchSystem *ps = dowsingMachine->poketchSys;
            Free(dowsingMachine);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchDowsingMachine *) appData)->shouldExit = true;
}

static void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchDowsingMachine *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchDowsingMachine *appData) {
    uint32_t x, y;

    if (appData->shouldExit) {
        PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (CheckScreenTapped(appData, &x, &y)) {
                FindNearbyHiddenItems(appData, x, y);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_009_sseq);
                PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING);
                appData->subState = 1;
            }
            break;
        case 1:
            if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
                appData->subState = 0;
                break;
            }

            if ((PoketchSystem_IsPlayerMoving(appData->poketchSys) == true) || PoketechSystem_IsRunningTask(appData->poketchSys)) {
                PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
                appData->subState = 2;
                break;
            }

            if (CheckScreenTapped(appData, &x, &y)) {
                FindNearbyHiddenItems(appData, x, y);
                PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
                appData->subState = 3;
                break;
            }
            break;
        case 2:
            if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
                appData->subState = 0;
            }
            break;
        case 3:
            if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_009_sseq);
                PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING);
                appData->subState = 1;
            }
            break;
    }

    return false;
}

static bool CheckScreenTapped(PoketchDowsingMachine *appData, uint32_t *x, uint32_t *y) {
    if (PoketechSystem_IsRunningTask(appData->poketchSys) == false) {
        if (TouchScreen_GetTapState(x, y)) {
            if ((*x - 24 < 176) & (*y - 24 < 144)) {
                return true;
            }
        }
    }

    return false;
}

static void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y) {
    static const float sRangeDistances[] = {
        8,
        24,
        48,
    };
    HiddenItemTilePosition *hiddenItems = FieldSystem_GetNearbyHiddenItems(PoketchSystem_GetFieldSystem(appData->poketchSys));
    DowsingMachineData *dowsingData = &appData->dowsingData;

    dowsingData->dowsingResult = DOWSING_RESULT_NO_ITEMS;
    dowsingData->touchX = x;
    dowsingData->touchY = y;
    dowsingData->itemCount = 0;

    if (hiddenItems) {
        int itemX, itemY;

        for (int i = 0; hiddenItems[i].range != 0xff; i++) {
            GetItemScreenPosition(hiddenItems[i].screenTileX, hiddenItems[i].screenTileZ, &itemX, &itemY);
            float itemDistance = sqrtf((float) ((itemX - x) * (itemX - x) + (itemY - y) * (itemY - y)));

            if (itemDistance <= sRangeDistances[hiddenItems[i].range]) {
                if (dowsingData->itemCount < MAX_DOWSING_ITEMS) {
                    dowsingData->itemPositions[dowsingData->itemCount].x = itemX;
                    dowsingData->itemPositions[dowsingData->itemCount].y = itemY;
                    dowsingData->itemPositions[dowsingData->itemCount].range = hiddenItems[i].range;
                    dowsingData->itemCount++;
                    dowsingData->dowsingResult = DOWSING_RESULT_NEARBY_ITEMS;
                }
            } else if (itemDistance <= sRangeDistances[NELEMS(sRangeDistances) - 1]) {
                if (dowsingData->dowsingResult == DOWSING_RESULT_NO_ITEMS) {
                    dowsingData->dowsingResult = DOWSING_RESULT_FAR_ITEMS;
                }
            }
        }

        Heap_Free(hiddenItems);
    }
}

static void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y) {
    screenTileX -= 7;
    screenTileZ -= 7;

    *x = 112 + (screenTileX * 11);
    *y = 101 + (screenTileZ * 11);
}

static bool State_UnloadApp(PoketchDowsingMachine *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchDowsingMachineGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
