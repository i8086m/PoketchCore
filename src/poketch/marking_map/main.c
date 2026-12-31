#include "nitro/nitro.h"

#include "poketch/marking_map/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch.h"
#include "platinum/special_encounter.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"

typedef struct {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    MarkingMapData mapData;
    MarkingMapGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    Roamer *roamers[ROAMING_SLOT_MAX];
    uint8_t markerOrder[NUM_MARKING_MAP_ICONS];
    uint8_t roamerLookups;
} PoketchMarkingMap;

typedef bool (*StateFunc)(PoketchMarkingMap *);

enum MarkingMapState {
    STATE_LOAD_APP = 0,
    STATE_IDLE,
    STATE_MOVING_MARKER,
    STATE_SHUTDOWN,
};

void MarkingMap_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfi, uint32_t appID);

static bool Init(PoketchMarkingMap *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchMarkingMap *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchMarkingMap *appData, enum MarkingMapState newState);

static bool State_LoadApp(PoketchMarkingMap *appData);

static bool State_Idle(PoketchMarkingMap *appData);

static bool State_MovingMarker(PoketchMarkingMap *appData);

static bool State_UnloadApp(PoketchMarkingMap *appData);

static void UpdateMarkerPriorities(PoketchMarkingMap *appData, int activeMarker);

static bool CheckPositionsUpdated(PoketchMarkingMap *appData);

void MarkingMap_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchMarkingMap *markingMap = Heap_Alloc(sizeof(PoketchMarkingMap));

    if (markingMap != nullptr) {
        if (Init(markingMap, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, markingMap, 1) != nullptr) {
                *appData = markingMap;
                return true;
            }
        }

        Heap_Free(markingMap);
    }

    return false;
}

static bool Init(PoketchMarkingMap *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    int i;

    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);

    for (i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
        appData->mapData.markers[i].isMoving = true;
        appData->mapData.markers[i].priority = i;

        Poketch_MapMarkerPos(appData->poketch, i, &appData->mapData.markers[i].x, &appData->mapData.markers[i].y);

        appData->mapData.markers[i].x += POKETCH_SCREEN_MIN_X;
        appData->mapData.markers[i].y += POKETCH_SCREEN_MIN_Y;
        appData->mapData.markers[i].isMoving = false;
        appData->markerOrder[i] = i;
    }

    appData->mapData.activeMarker = 0;
    appData->mapData.markerMoving = false;
    appData->mapData.positionsUpdated = false;

    for (i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        appData->mapData.showHiddenLocation[i] = SystemVars_CheckHiddenLocation(i);
    }

    SpecialEncounter *speEnc = SaveData_GetSpecialEncounters();

    for (i = 0; i < ROAMING_SLOT_MAX; i++) {
        appData->roamers[i] = SpecialEncounter_GetRoamer(speEnc, i);
        appData->mapData.roamerData[i].isActive = Roamer_GetData(appData->roamers[i], ROAMER_DATA_ACTIVE);
        appData->roamerLookups = 0;
    }

    PoketchMap_GetPlayerLocation(PoketchSystem_GetFieldSystem(poketchSys), &appData->mapData.playerX, &appData->mapData.playerY);

    if (PoketchMarkingMapGraphics_New(&appData->graphics, &appData->mapData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->poketchSys = poketchSys;
        return true;
    }

    return false;
}

static void Free(PoketchMarkingMap *appData) {
    for (int i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
        Poketch_SetMapMarker(appData->poketch, i, appData->mapData.markers[i].x - POKETCH_SCREEN_MIN_X, appData->mapData.markers[i].y - POKETCH_SCREEN_MIN_Y);
    }

    PoketchMarkingMapGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_Idle,
        State_MovingMarker,
        State_UnloadApp
    };

    PoketchMarkingMap *markingMap = appData;

    if (markingMap->state < NELEMS(stateFuncs)) {
        if (stateFuncs[markingMap->state](markingMap)) {
            PoketchSystem *ps = markingMap->poketchSys;
            Free(markingMap);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchMarkingMap *) appData)->shouldExit = true;
}

static void ChangeState(PoketchMarkingMap *markingMap, enum MarkingMapState newState) {
    if (markingMap->shouldExit == false) {
        markingMap->state = newState;
    } else {
        markingMap->state = STATE_SHUTDOWN;
    }

    markingMap->subState = 0;
}

static bool State_LoadApp(PoketchMarkingMap *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMarkingMapGraphics_StartTask(appData->graphics, MARKING_MAP_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchMarkingMapGraphics_TaskIsNotActive(appData->graphics, MARKING_MAP_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_IDLE);
            }
            break;
    }

    return false;
}

static bool State_Idle(PoketchMarkingMap *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    appData->mapData.positionsUpdated = CheckPositionsUpdated(appData);
    appData->mapData.markerMoving = false;

    uint32_t x, y;
    if (PoketchSystem_GetDisplayTappedCoords(&x, &y)) {
        for (int i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
            int marker = appData->markerOrder[i];
            int distX = appData->mapData.markers[marker].x - x;

            if ((distX >= -8) && (distX <= 8)) {
                int distY = appData->mapData.markers[marker].y - y;

                if ((distY >= -8) && (distY <= 8)) {
                    UpdateMarkerPriorities(appData, marker);
                    appData->mapData.markers[marker].x = x;
                    appData->mapData.markers[marker].y = y;
                    appData->mapData.markers[marker].isMoving = true;
                    appData->mapData.activeMarker = marker;
                    appData->mapData.markerMoving = true;
                    ChangeState(appData, STATE_MOVING_MARKER);
                    break;
                }
            }
        }
    }

    return false;
}

static bool State_MovingMarker(PoketchMarkingMap *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    appData->mapData.positionsUpdated = CheckPositionsUpdated(appData);

    uint32_t x, y;
    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        appData->mapData.markers[appData->mapData.activeMarker].x = x;
        appData->mapData.markers[appData->mapData.activeMarker].y = y;
    } else {
        appData->mapData.markers[appData->mapData.activeMarker].isMoving = false;
        ChangeState(appData, STATE_IDLE);
    }

    return false;
}

static bool State_UnloadApp(PoketchMarkingMap *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMarkingMapGraphics_StartTask(appData->graphics, MARKING_MAP_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchMarkingMapGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static void UpdateMarkerPriorities(PoketchMarkingMap *appData, int activeMarker) {
    if (appData->markerOrder[0] != activeMarker) {
        int i;

        for (i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
            if (appData->markerOrder[i] == activeMarker) {
                break;
            }
        }

        while (i) {
            appData->markerOrder[i] = appData->markerOrder[i - 1];
            i--;
        }

        appData->markerOrder[0] = activeMarker;

        for (i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
            int marker = appData->markerOrder[i];
            appData->mapData.markers[marker].priority = i;
        }
    }
}

static bool CheckPositionsUpdated(PoketchMarkingMap *appData) {
    bool updated = false;

    if (PoketchSystem_IsPlayerMoving(appData->poketchSys)) {
        int x, y;

        PoketchMap_GetPlayerLocation(PoketchSystem_GetFieldSystem(appData->poketchSys), &x, &y);

        if ((x != appData->mapData.playerX) || (y != appData->mapData.playerY)) {
            appData->mapData.playerX = x;
            appData->mapData.playerY = y;
            updated = true;
        }

        if (++appData->roamerLookups >= 5) {
            for (int i = 0; i < ROAMING_SLOT_MAX; i++) {
                if (appData->mapData.roamerData[i].isActive == false) {
                    appData->mapData.roamerData[i].isActive = Roamer_GetData(appData->roamers[i], ROAMER_DATA_ACTIVE);

                    if (appData->mapData.roamerData[i].isActive) {
                        updated = true;
                    }
                }

                if (appData->mapData.roamerData[i].isActive) {
                    appData->mapData.roamerData[i].mapID = Roamer_GetData(appData->roamers[i], ROAMER_DATA_MAP_ID);
                    updated = true;
                }
            }
        }
    }

    return updated;
}
