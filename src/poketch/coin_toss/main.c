#include "nitro/nitro.h"

#include "poketch/coin_toss/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/math_util.h"
#include "platinum/poketch_memory.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"

typedef struct PoketchCoinToss {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint32_t appID;
    CoinTossResult coin;
    CoinTossGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchCoinToss;

typedef bool (*StateFunc)(PoketchCoinToss *);

enum CoinTossState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void CoinToss_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchCoinToss *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState);

static bool State_LoadApp(PoketchCoinToss *appData);

static bool State_UpdateApp(PoketchCoinToss *appData);

static bool State_UnloadApp(PoketchCoinToss *appData);

static bool CheckCoinTapped(void);

void CoinToss_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchCoinToss *coinToss = Heap_Alloc(sizeof(PoketchCoinToss));

    if (coinToss != nullptr) {
        if (Init(coinToss, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, coinToss, 1) != nullptr) {
                *appData = coinToss;
                return true;
            }
        }

        Heap_Free(coinToss);
    }

    return false;
}

static bool Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    appData->appID = appID;

    if (!PoketchMemory_Read32(appID, &appData->coin, sizeof(appData->coin))) {
        appData->coin.isHeads = true;
    }

    if (PoketchCoinTossGraphics_New(&appData->graphics, &appData->coin, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->poketchSys = poketchSys;
        return true;
    }

    return false;
}

static void Free(PoketchCoinToss *appData) {
    PoketchMemory_Write32(appData->appID, &appData->coin, sizeof(appData->coin));
    PoketchCoinTossGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCoinToss *coinToss = appData;

    if (coinToss->state < NELEMS(stateFuncs)) {
        if (stateFuncs[coinToss->state](coinToss)) {
            PoketchSystem *ps = coinToss->poketchSys;
            Free(coinToss);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchCoinToss *) appData)->shouldExit = true;
}

static void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState) {
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchCoinToss *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchCoinTossGraphics_TaskIsNotActive(appData->graphics, COIN_TOSS_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchCoinToss *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
    }

    switch (appData->subState) {
        case 0:
            if (CheckCoinTapped()) {
                appData->coin.isHeads = MTRNG_Next() % 2;
                PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_TOSS_COIN);
                appData->subState++;
            }
            break;
        case 1:
            if (PoketchCoinTossGraphics_TaskIsNotActive(appData->graphics, COIN_TOSS_GRAPHICS_TOSS_COIN)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchCoinToss *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchCoinTossGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static bool CheckCoinTapped(void) {
    uint32_t x, y;

    if (PoketchSystem_GetDisplayTappedCoords(&x, &y)) {
        x = (COIN_REST_POSITION_X - x) * (COIN_REST_POSITION_X - x);
        y = (COIN_REST_POSITION_Y - y) * (COIN_REST_POSITION_Y - y);

        if (x + y < COIN_RADIUS * COIN_RADIUS) {
            return true;
        }
    }

    return false;
}
