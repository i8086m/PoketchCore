#include "nitro/nitro.h"

#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"
#include "poketch/trainer_counter/graphics.h"
#include "platinum/field/field_system_decl.h"
#include "platinum/radar_chain_records.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchTrainerCounter {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    TrainerCounterData chainData;
    TrainerCounterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    uint32_t pressedIcon;
} PoketchTrainerCounter;

typedef bool (*StateFunc)(PoketchTrainerCounter *);

enum TrainerCounterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void TrainerCounter_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchTrainerCounter *appData);

static void Exit(void *appData);

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);

static bool State_LoadApp(PoketchTrainerCounter *appData);

static bool State_UpdateApp(PoketchTrainerCounter *appData);

static bool State_UnloadApp(PoketchTrainerCounter *appData);

void TrainerCounter_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchTrainerCounter *trainerCounter = Heap_Alloc(sizeof(PoketchTrainerCounter));

    if (trainerCounter != nullptr) {
        if (Init(trainerCounter, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, trainerCounter, 1) != nullptr) {
                *appData = trainerCounter;
                return true;
            }
        }

        Heap_Free(trainerCounter);
    }

    return false;
}

static bool Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sMonHitboxes[] = {
        {.rect = {.top = 62, .bottom = 98, .left = 88, .right = 136}},
        {.rect = {.top = 78, .bottom = 114, .left = 152, .right = 200}},
        {.rect = {.top = 86, .bottom = 122, .left = 24, .right = 72}}
    };

    FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(poketchSys);
    appData->chainData.activeChain = RadarChainRecords_GetActiveChain(fieldSystem);

    if (appData->chainData.activeChain) {
        appData->chainData.activeSpecies = GetRadarSpecies(fieldSystem);
    } else {
        appData->chainData.activeSpecies = SPECIES_NONE;
    }

    for (int i = 0; i < NUM_RADAR_RECORDS; i++) {
        appData->chainData.bestChains[i] = RadarChainRecords_GetChainCount(fieldSystem, i);
        appData->chainData.bestChainSpecies[i] = RadarChainRecords_GetSpecies(fieldSystem, i);
    }

    appData->chainData.bestChainsCount = RadarChainRecords_GetNumFilledSlots(fieldSystem);

    if (PoketchTrainerCounterGraphics_New(&appData->graphics, &appData->chainData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sMonHitboxes, NELEMS(sMonHitboxes), TouchCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->pressedIcon = 0;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchTrainerCounter *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchTrainerCounterGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchTrainerCounter *trainerCounter = appData;

    if (trainerCounter->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(trainerCounter->poketchSys, trainerCounter->buttonManager);

        if (stateFuncs[trainerCounter->state](trainerCounter)) {
            PoketchSystem *ps = trainerCounter->poketchSys;
            Free(trainerCounter);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchTrainerCounter *) appData)->shouldExit = true;
}

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchTrainerCounter *trainerCounter = appData;

    trainerCounter->pressedIcon = buttonID;
    trainerCounter->buttonState = buttonState;
}

static void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchTrainerCounter *appData) {
    switch (appData->subState) {
        case 0:
            PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchTrainerCounterGraphics_TaskIsNotActive(appData->graphics, TRAINER_COUNTER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchTrainerCounter *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    enum Species activeSpecies;

    FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(appData->poketchSys);
    appData->chainData.activeChain = RadarChainRecords_GetActiveChain(fieldSystem);

    if (appData->chainData.activeChain == 0) {
        activeSpecies = SPECIES_NONE;
    } else {
        activeSpecies = GetRadarSpecies(fieldSystem);
    }

    if (activeSpecies != appData->chainData.activeSpecies) {
        appData->chainData.activeSpecies = activeSpecies;
        PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_REFRESH);
        return false;
    }

    if (PoketchTrainerCounterGraphics_TaskIsNotActive(appData->graphics, TRAINER_COUNTER_GRAPHICS_PLAY_CRY)) {
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            if (appData->pressedIcon < appData->chainData.bestChainsCount) {
                int pressedPosition = appData->pressedIcon;

                if (appData->chainData.bestChains[pressedPosition]) {
                    appData->chainData.pressedIcon = pressedPosition;
                    PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_PLAY_CRY);
                }
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        }
    }

    return false;
}

static bool State_UnloadApp(PoketchTrainerCounter *appData) {
    switch (appData->subState) {
        case 0:
            PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchTrainerCounterGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
