#include "nitro/nitro.h"

#include "platinum/enums/pokemon_types.h"

#include "poketch/move_tester/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch_memory.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchMoveTester {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint32_t appID;
    MoveTesterData moveTesterData;
    PoketchMoveTesterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    uint32_t buttonState;
} PoketchMoveTester;

typedef bool (*StateFunc)(PoketchMoveTester *);

enum MoveTesterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

#define X(__d) MT_##__d##_X
#define ______ X(1_0)

enum MoveTesterMatchup {
    MT_1_0_X = 0, // Regularly effective  1.0x
    MT_2_0_X = 1, // Super effective      2.0x
    MT_0_5_X = -1, // Not very effective   0.5x
    MT_0_0_X = -10, // Not effective        0.0x
};


static const int8_t sMoveTesterTypeChart[NUM_POKEMON_TYPES][NUM_POKEMON_TYPES] =
{
    //                                                                                Defending Type
    //  Normal Fighting Flying  Poison  Ground  Rock    Bug    Ghost    Steel   Mystery Fire    Water   Grass  Electric Psychic Ice     Dragon  Dark
    // Attacking Type
    [TYPE_NORMAL] = {
        ______, ______, ______, ______, ______, X(0_5), ______, X(0_0), X(0_5), ______, ______, ______, ______, ______, ______, ______, ______, ______
    },
    [TYPE_FIGHTING] = {
        X(2_0), ______, X(0_5), X(0_5), ______, X(2_0), X(0_5), X(0_0), X(2_0), ______, ______, ______, ______, ______, X(0_5), X(2_0), ______, X(2_0)
    },
    [TYPE_FLYING] = {
        ______, X(2_0), ______, ______, ______, X(0_5), X(2_0), ______, X(0_5), ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______
    },
    [TYPE_POISON] = {
        ______, ______, ______, X(0_5), X(0_5), X(0_5), ______, X(0_5), X(0_0), ______, ______, ______, X(2_0), ______, ______, ______, ______, ______
    },
    [TYPE_GROUND] = {
        ______, ______, X(0_0), X(2_0), ______, X(2_0), X(0_5), ______, X(2_0), ______, X(2_0), ______, X(0_5), X(2_0), ______, ______, ______, ______
    },
    [TYPE_ROCK] = {
        ______, X(0_5), X(2_0), ______, X(0_5), ______, X(2_0), ______, X(0_5), ______, X(2_0), ______, ______, ______, ______, X(2_0), ______, ______
    },
    [TYPE_BUG] = {
        ______, X(0_5), X(0_5), X(0_5), ______, ______, ______, X(0_5), X(0_5), ______, X(0_5), ______, X(2_0), ______, X(2_0), ______, ______, X(2_0)
    },
    [TYPE_GHOST] = {
        X(0_0), ______, ______, ______, ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5)
    },
    [TYPE_STEEL] = {
        ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5), ______, X(0_5), X(0_5), ______, X(0_5), ______, X(2_0), ______, ______
    },
    [TYPE_MYSTERY] = {
        ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______
    },
    [TYPE_FIRE] = {
        ______, ______, ______, ______, ______, X(0_5), X(2_0), ______, X(2_0), ______, X(0_5), X(0_5), X(2_0), ______, ______, X(2_0), X(0_5), ______
    },
    [TYPE_WATER] = {
        ______, ______, ______, ______, X(2_0), X(2_0), ______, ______, ______, ______, X(2_0), X(0_5), X(0_5), ______, ______, ______, X(0_5), ______
    },
    [TYPE_GRASS] = {
        ______, ______, X(0_5), X(0_5), X(2_0), X(2_0), X(0_5), ______, X(0_5), ______, X(0_5), X(2_0), X(0_5), ______, ______, ______, X(0_5), ______
    },
    [TYPE_ELECTRIC] = {
        ______, ______, X(2_0), ______, X(0_0), ______, ______, ______, ______, ______, ______, X(2_0), X(0_5), X(0_5), ______, ______, X(0_5), ______
    },
    [TYPE_PSYCHIC] = {
        ______, X(2_0), ______, X(2_0), ______, ______, ______, ______, X(0_5), ______, ______, ______, ______, ______, X(0_5), ______, ______, X(0_0)
    },
    [TYPE_ICE] = {
        ______, ______, X(2_0), ______, X(2_0), ______, ______, ______, X(0_5), ______, X(0_5), X(0_5), X(2_0), ______, ______, X(0_5), X(2_0), ______
    },
    [TYPE_DRAGON] = {
        ______, ______, ______, ______, ______, ______, ______, ______, X(0_5), ______, ______, ______, ______, ______, ______, ______, X(2_0), ______
    },
    [TYPE_DARK] = {
        ______, X(0_5), ______, ______, ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5)
    }
};


#undef X
#undef ______

// This table is the order in which the types are displayed in the Move Tester app. It's only used for the order visually and has no relevance for the order of the above table.
static const uint8_t sMoveTesterTypeOrder[] = {
    TYPE_NORMAL,
    TYPE_FIRE,
    TYPE_WATER,
    TYPE_ELECTRIC,
    TYPE_GRASS,
    TYPE_ICE,
    TYPE_FIGHTING,
    TYPE_POISON,
    TYPE_GROUND,
    TYPE_FLYING,
    TYPE_PSYCHIC,
    TYPE_BUG,
    TYPE_ROCK,
    TYPE_GHOST,
    TYPE_DRAGON,
    TYPE_DARK,
    TYPE_STEEL
};

void MoveTester_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void InitData(MoveTesterData *moveTesterData);

static void Free(PoketchMoveTester *appData);

static void Exit(void *appData);

static void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState);

static void Task_Main(SysTask *task, void *appData);

static bool State_LoadApp(PoketchMoveTester *appData);

static bool State_UpdateApp(PoketchMoveTester *appData);

static bool State_UnloadApp(PoketchMoveTester *appData);

static void ButtonChanged(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static uint32_t GetExclamationCount(uint32_t attackType, uint32_t defenderType1, uint32_t defenderType2);

static uint32_t GetTypeAfterShift(int32_t type, int32_t shift, bool isType2);

void MoveTester_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchMoveTester *moveTester = Heap_Alloc(sizeof(PoketchMoveTester));

    if (moveTester != nullptr) {
        if (Init(moveTester, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, moveTester, 1) != nullptr) {
                *appData = moveTester;
                return true;
            }
        }

        Heap_Free(moveTester);
    }

    return false;
}

static bool Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sHitTableMoveTester[] = {
        {.rect = {.top = 112, .bottom = 144, .left = 16, .right = 40}},
        {.rect = {.top = 112, .bottom = 144, .left = 104, .right = 128}},
        {.rect = {.top = 24, .bottom = 56, .left = 96, .right = 120}},
        {.rect = {.top = 24, .bottom = 56, .left = 184, .right = 208}},
        {.rect = {.top = 56, .bottom = 88, .left = 96, .right = 120}},
        {.rect = {.top = 56, .bottom = 88, .left = 184, .right = 208}},
    };

    appData->appID = appID;

    if (PoketchMemory_Read32(appID, &appData->moveTesterData, sizeof(appData->moveTesterData)) == false) {
        InitData(&appData->moveTesterData);
    }

    if (PoketchMoveTesterGraphics_New(&(appData->graphics), &(appData->moveTesterData), bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sHitTableMoveTester, NELEMS(sHitTableMoveTester), ButtonChanged, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void InitData(MoveTesterData *moveTesterData) {
    moveTesterData->lastButtonPressed = TYPE_NORMAL;
    moveTesterData->attackType = TYPE_NORMAL;
    moveTesterData->defenderType1 = TYPE_NORMAL;
    moveTesterData->defenderType2 = MOVE_TESTER_NONE_SELECTED;
    moveTesterData->exclamCount = GetExclamationCount(moveTesterData->attackType, moveTesterData->defenderType1, moveTesterData->defenderType2);
}

static void Free(PoketchMoveTester *appData) {
    PoketchMemory_Write32(appData->appID, &appData->moveTesterData, sizeof(appData->moveTesterData));
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchMoveTesterGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchMoveTester *moveTester = appData;

    if (moveTester->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(moveTester->poketchSys, moveTester->buttonManager);

        if (stateFuncs[moveTester->state](moveTester)) {
            PoketchSystem *ps = moveTester->poketchSys;
            Free(moveTester);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void ButtonChanged(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchMoveTester *moveTester = appData;

    moveTester->moveTesterData.lastButtonPressed = buttonID;
    moveTester->buttonState = buttonState;
}

static void Exit(void *appData) {
    PoketchMoveTester *moveTester = appData;
    moveTester->shouldExit = true;
}

static void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchMoveTester *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchMoveTesterGraphics_TaskIsNotActive(appData->graphics, MOVE_TESTER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchMoveTester *appData) {
    if (appData->shouldExit) {
        if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
            ChangeState(appData, STATE_SHUTDOWN);
        }

        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_PRESSED);
                appData->subState++;
            }
            break;
        case 1:
            if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
                PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_RELEASED);
                appData->subState = 0;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
                switch (appData->moveTesterData.lastButtonPressed) {
                    case 0:
                        appData->moveTesterData.attackType = GetTypeAfterShift(appData->moveTesterData.attackType, -1, false);
                        break;
                    case 1:
                        appData->moveTesterData.attackType = GetTypeAfterShift(appData->moveTesterData.attackType, 1, false);
                        break;
                    case 2:
                        appData->moveTesterData.defenderType1 = GetTypeAfterShift(appData->moveTesterData.defenderType1, -1, false);
                        break;
                    case 3:
                        appData->moveTesterData.defenderType1 = GetTypeAfterShift(appData->moveTesterData.defenderType1, 1, false);
                        break;
                    case 4:
                        appData->moveTesterData.defenderType2 = GetTypeAfterShift(appData->moveTesterData.defenderType2, -1, true);
                        break;
                    case 5:
                        appData->moveTesterData.defenderType2 = GetTypeAfterShift(appData->moveTesterData.defenderType2, 1, true);
                        break;
                }

                appData->moveTesterData.exclamCount = GetExclamationCount(appData->moveTesterData.attackType, appData->moveTesterData.defenderType1,
                                                                          appData->moveTesterData.defenderType2);
                PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_RELEASED);
                PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_UPDATE);
                appData->subState++;
                break;
            }
            break;
        case 2:
            if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchMoveTester *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static uint32_t GetExclamationCount(uint32_t attackType, uint32_t defenderType1, uint32_t defenderType2) {
    if ((sMoveTesterTypeChart[attackType][defenderType1] == MT_0_0_X) || (
            (defenderType2 != MOVE_TESTER_NONE_SELECTED) && (sMoveTesterTypeChart[attackType][defenderType2] == MT_0_0_X))) {
        return 0;
    } else {
        uint32_t exclamationCount = 3;

        exclamationCount += sMoveTesterTypeChart[attackType][defenderType1];

        if ((defenderType2 != MOVE_TESTER_NONE_SELECTED) && (defenderType2 != defenderType1)) {
            exclamationCount += sMoveTesterTypeChart[attackType][defenderType2];
        }

        return exclamationCount;
    }
}

static uint32_t GetTypeAfterShift(int32_t currentType, int32_t shift, bool isType2) {
    int index;

    for (index = 0; index < NELEMS(sMoveTesterTypeOrder); index++) {
        if (sMoveTesterTypeOrder[index] == currentType) {
            break;
        }
    }

    if (index == NELEMS(sMoveTesterTypeOrder)) {
        return (shift > 0) ? sMoveTesterTypeOrder[0] : sMoveTesterTypeOrder[(NELEMS(sMoveTesterTypeOrder) - 1)];
    }

    index += shift;

    if (index >= (int) (NELEMS(sMoveTesterTypeOrder))) {
        if (isType2) {
            return MOVE_TESTER_NONE_SELECTED;
        }

        index = 0;
    }

    if (index < 0) {
        if (isType2) {
            return MOVE_TESTER_NONE_SELECTED;
        }

        index = NELEMS(sMoveTesterTypeOrder) - 1;
    }

    return sMoveTesterTypeOrder[index];
}
