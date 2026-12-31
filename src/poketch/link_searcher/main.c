#include "nitro/nitro.h"

#include "poketch/link_searcher/graphics.h"
#include "poketch/poketch_system.h"
#include "platinum/field/field_system.h"

#include "platinum/bg_window.h"
#include "platinum/game_data.h"
#include "platinum/heap.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define COMM_STATE_IDLE      0
#define COMM_STATE_SEARCHING 1
#define COMM_STATE_CONNECTED 2
#define COMM_STATE_CLOSE     3

typedef struct PoketchLinkSearcher {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    LinkResults results;
    LinkSearcherGraphics *graphics;
    PoketchSystem *poketchSys;
    uint32_t subStateTimer;
    uint8_t commState;
    uint8_t killCommSys;
} PoketchLinkSearcher;

typedef bool (*StateFunc)(PoketchLinkSearcher *);

enum LinkSearcherState {
    STATE_LOAD_APP = 0,
    STATE_INTRO_SCREEN,
    STATE_SHOW_RESULTS,
    STATE_UNUSABLE_ERROR,
    STATE_DONT_MOVE_ERROR,
    STATE_SHUTDOWN,
};

void LinkSearcher_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchLinkSearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchLinkSearcher *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState);

static bool State_LoadApp(PoketchLinkSearcher *appData);

static bool State_OnIntroScreen(PoketchLinkSearcher *appData);

static bool State_ShowResults(PoketchLinkSearcher *appData);

static bool State_UnusableError(PoketchLinkSearcher *appData);

static bool State_DontMoveError(PoketchLinkSearcher *appData);

static bool State_UnloadApp(PoketchLinkSearcher *appData);

static bool CheckPlayerMoving(PoketchLinkSearcher *appData);

static bool ScreenIsPressed(PoketchLinkSearcher *appData);

static bool UpdateLinkSearchResults(PoketchLinkSearcher *appData);

static void UpdateCommState(PoketchLinkSearcher *appData);

static void StartLinkSearch(PoketchLinkSearcher *appData);

static bool LinkResultsReady(PoketchLinkSearcher *appData);

static void StopLinkSearch(PoketchLinkSearcher *appData);

static bool CommStateIdle(PoketchLinkSearcher *appData);

void LinkSearcher_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchLinkSearcher *linkSearcher = Heap_Alloc(sizeof(PoketchLinkSearcher));

    if (linkSearcher != nullptr) {
        if (Init(linkSearcher, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, linkSearcher, 1) != nullptr) {
                *appData = linkSearcher;
                return true;
            }
        }

        Heap_Free(linkSearcher);
    }

    return false;
}

static bool Init(PoketchLinkSearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    if (PoketchLinkSearcherGraphics_New(&appData->graphics, &appData->results, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->commState = COMM_STATE_IDLE;
        appData->killCommSys = false;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchLinkSearcher *appData) {
    PoketchLinkSearchGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_OnIntroScreen,
        State_ShowResults,
        State_UnusableError,
        State_DontMoveError,
        State_UnloadApp
    };

    PoketchLinkSearcher *linkSearcher = appData;

    if (linkSearcher->state < NELEMS(stateFuncs)) {
        UpdateCommState(linkSearcher);

        if (stateFuncs[linkSearcher->state](linkSearcher)) {
            PoketchSystem *ps = linkSearcher->poketchSys;
            Free(linkSearcher);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchLinkSearcher *) appData)->shouldExit = true;
}

static void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState) {
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchLinkSearcher *appData) {
    switch (appData->subState) {
        case 0:
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchLinkSearcherGraphics_TaskIsNotActive(appData->graphics, LINK_SEARCHER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_INTRO_SCREEN);
            }
            break;
    }

    return false;
}

static bool State_OnIntroScreen(PoketchLinkSearcher *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (appData->subState == 0 && ScreenIsPressed(appData)) {
        if (CommStateIdle(appData)) {
            FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(appData->poketchSys);

            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_SEARCHING);

            // The following is never true ingame,
            // because MAP_TYPE_POKECENTER is never used for any building
            /*if (MapHeader_IsAtPokemonCenter()) {
                ChangeState(appData, STATE_UNUSABLE_ERROR);
            } else */
            ChangeState(appData, STATE_SHOW_RESULTS);
        } else {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
        }
    }

    return false;
}

static bool State_ShowResults(PoketchLinkSearcher *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            StartLinkSearch(appData);
            appData->subStateTimer = 0;
            appData->subState++;
            break;
        case 1:
            if (CheckPlayerMoving(appData)) {
                ChangeState(appData, STATE_DONT_MOVE_ERROR);
                return false;
            }

            if (appData->subStateTimer < 60) {
                appData->subStateTimer++;
            }

            if (LinkResultsReady(appData) && appData->subStateTimer >= 60) {
                UpdateLinkSearchResults(appData);
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_RESULTS);
                appData->subStateTimer = 0;
                appData->subState++;
            }
            break;
        case 2:
            if (CheckPlayerMoving(appData) || ScreenIsPressed(appData)) {
                StopLinkSearch(appData);
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
                ChangeState(appData, STATE_INTRO_SCREEN);
                return false;
            }

            if (++appData->subStateTimer >= 30) {
                appData->subStateTimer = 0;

                if (UpdateLinkSearchResults(appData)) {
                    PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_RESULTS);
                }
            }
            break;
    }

    return false;
}

static bool CheckPlayerMoving(PoketchLinkSearcher *appData) {
    if (PoketechSystem_IsRunningTask(appData->poketchSys)) {
        return true;
    }

    if (PoketchSystem_IsPlayerMoving(appData->poketchSys)) {
        return true;
    }

    return false;
}

static bool State_UnusableError(PoketchLinkSearcher *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            appData->subStateTimer = 0;
            appData->subState++;
        case 1:
            if (++appData->subStateTimer >= 60) {
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_UNUSABLE);
                appData->subState++;
            }
            break;
        case 2:
            if (ScreenIsPressed(appData)) {
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
                ChangeState(appData, STATE_INTRO_SCREEN);
            }
            break;
    }

    return false;
}

static bool State_DontMoveError(PoketchLinkSearcher *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            StopLinkSearch(appData);
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_DONT_MOVE);
            appData->subState++;
            break;
        case 1:
            if (ScreenIsPressed(appData)) {
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
                ChangeState(appData, STATE_INTRO_SCREEN);
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchLinkSearcher *appData) {
    switch (appData->subState) {
        case 0:
            StopLinkSearch(appData);
            appData->subState++;
        case 1:
            if (CommStateIdle(appData)) {
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_FREE);
                appData->subState++;
            }
            break;
        case 2:
            if (PoketchLinkSearcherGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static bool ScreenIsPressed(PoketchLinkSearcher *appData) {
    if (!PoketechSystem_IsRunningTask(appData->poketchSys)) {
        uint32_t x, y;

        if (TouchScreen_GetTapState(&x, &y)) {
            if (INSIDE_POKETCH_SCREEN(x, y)) {
                return true;
            }
        }
    }

    return false;
}

static bool UpdateLinkSearchResults(PoketchLinkSearcher *appData) {
    static const uint8_t sUnionRoomLinkIDs[] = {
        9, 13, 7, 18, 26
    };
    static const uint8_t sUndergroundIDs[] = {
        10
    };
    static const uint8_t sColosseumIDs[] = {
        1, 2, 3, 4, 5
    };
    static const uint8_t sOtherLinksLinkIDs[] = {
        0, 6, 8, 11, 12, 14, 16, 27, 28, 30, 31, 32
    };
    static const struct {
        const uint8_t *linkIDs;
        uint32_t numElems;
    } linkTypes[] = {
        {sUnionRoomLinkIDs, NELEMS(sUnionRoomLinkIDs)},
        {sUndergroundIDs, NELEMS(sUndergroundIDs)},
        {sColosseumIDs, NELEMS(sColosseumIDs)},
        {sOtherLinksLinkIDs, NELEMS(sOtherLinksLinkIDs)}
    };
    int i;
    bool updated = false;

    for (i = 0; i < NELEMS(linkTypes); i++) {
        int j, hits;

        for (j = 0, hits = 0; j < linkTypes[i].numElems; j++) {
            hits += CommManager_GetLinkCount(linkTypes[i].linkIDs[j]);
        }

        if (hits != appData->results.results[i]) {
            appData->results.results[i] = hits;
            updated = true;
        }
    }

    return updated;
}

static void UpdateCommState(PoketchLinkSearcher *appData) {
    switch (appData->commState) {
        case COMM_STATE_IDLE:
            break;
        case COMM_STATE_SEARCHING:
            if (CommManager_IsPoketchSearching()) {
                appData->commState = COMM_STATE_CONNECTED;
            }
            break;
        case COMM_STATE_CONNECTED:
            if (appData->killCommSys) {
                CommManager_EndPoketchLinkSearch();
                appData->killCommSys = false;
                appData->commState = COMM_STATE_CLOSE;
            }
            break;
        case COMM_STATE_CLOSE:
            if (!CommSys_IsInitialized()) {
                appData->commState = COMM_STATE_IDLE;
            }
            break;
    }
}

static void StartLinkSearch(PoketchLinkSearcher *appData) {
    if (appData->commState == COMM_STATE_IDLE) {
        CommManager_InitializePoketchLinkSearch();
        appData->commState = COMM_STATE_SEARCHING;
    }
}

static bool LinkResultsReady(PoketchLinkSearcher *appData) {
    return appData->commState == COMM_STATE_CONNECTED;
}

static void StopLinkSearch(PoketchLinkSearcher *appData) {
    appData->killCommSys = true;
}

static bool CommStateIdle(PoketchLinkSearcher *appData) {
    return appData->commState == COMM_STATE_IDLE;
}
