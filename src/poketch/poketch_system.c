#include "poketch/poketch_system.h"

#include <string.h>

#include "platinum/enums/genders.h"

#include "poketch/poketch_button.h"
#include "poketch/poketch_graphics.h"
#include "poketch/poketch_task.h"
#include "platinum/field/field_system_decl.h"

#include "platinum/bg_window.h"
#include "platinum/field_system.h"
#include "platinum/field_task.h"
#include "platinum/heap.h"
#include "platinum/poketch_memory.h"
#include "platinum/sound_playback.h"
#include "platinum/sys_task.h"
#include "platinum/touch_screen.h"
#include "platinum/trainer_info.h"
#include "platinum/overlays.h"

#include "sound/pl_sound_data.naix"

static PoketchSystem *PoketchSystem_GetFromFieldSystem(void);

static bool PoketchSystem_InitInternal(PoketchSystem *poketchSys);

static void PoketchSystem_Shutdown(PoketchSystem *poketchSys);

static void PoketchSystem_MainTask(SysTask *task, void *system);

static void PoketchSystem_PostRender(SysTask *, void *system);

static void PoketchSystem_SetState(PoketchSystem *poketchSys, uint32_t state);

static void PoketchEvent_InitApp(PoketchSystem *poketchSys);

static void PoketchEvent_UpdateApp(PoketchSystem *poketchSys);

static void PoketchEvent_OnAppChange(PoketchSystem *poketchSys);

static void PoketchEvent_OnShutdown(PoketchSystem *poketchSys);

static void PoketchSystem_LoadApp(PoketchSystem *poketchSys, int appID);

static void PoketchSystem_UnloadApp(PoketchSystem *poketchSys);

static void PoketchSystem_InitApp(PoketchSystem *poketchSys, uint32_t param1);

static bool PoketchSystem_IsAppInitialized(PoketchSystem *poketchSys);

static void PoketchSystem_ShutdownApp(PoketchSystem *poketchSys);

static bool PoketchSystem_IsAppShutdown(PoketchSystem *poketchSys);

static bool PoketchSystem_ButtonInit(PoketchSystem *poketchSys);

static void PoketchSystem_ButtonShutdown(PoketchSystem *poketchSys);

static void PoketchSystem_ButtonUpdate(PoketchSystem *poketchSys);

static void PoketchSystem_OnButtonEvent(uint32_t buttonID, uint32_t buttonEvent, uint32_t touchEvent, void *system);

static bool PoketchSystem_StartTaskIfNotActive(PoketchGraphics_TaskData *taskData, uint32_t taskId);

static bool PoketchSystem_InsideScreenBounds(uint32_t x, uint32_t y);

// The order of this array determines the app order in the poketch.
static const struct {
    int appID;
    FSOverlayID overlayID;
} sAppOverlayIDs[] = {
    {POKETCH_APPID_DIGITALWATCH, poketch_digital_watch},
    {POKETCH_APPID_STOPWATCH, poketch_stopwatch},
    {POKETCH_APPID_CALCULATOR, poketch_calculator},
    {POKETCH_APPID_MEMOPAD, poketch_memo_pad},
    {POKETCH_APPID_ANALOGWATCH, poketch_analog_watch},
    {POKETCH_APPID_DOTART, poketch_dot_artist},
    {POKETCH_APPID_PARTYSTATUS, poketch_party_status},
    {POKETCH_APPID_FRIENDSHIPCHECKER, poketch_friendship_checker},
    {POKETCH_APPID_DOWSINGMACHINE, poketch_dowsing_machine},
    {POKETCH_APPID_COUNTER, poketch_counter},
    {POKETCH_APPID_PEDOMETER, poketch_pedometer},
    {POKETCH_APPID_DAYCARECHECKER, poketch_daycare_checker},
    {POKETCH_APPID_ROULETTE, poketch_roulette},
    {POKETCH_APPID_COINTOSS, poketch_coin_toss},
    {POKETCH_APPID_MOVETESTER, poketch_move_tester},
    {POKETCH_APPID_MATCHUPCHECKER, poketch_matchup_checker},
    {POKETCH_APPID_ALARMCLOCK, poketch_alarm_clock},
    {POKETCH_APPID_KITCHENTIMER, poketch_kitchen_timer},
    {POKETCH_APPID_MARKINGMAP, poketch_marking_map},
    {POKETCH_APPID_BERRYSEARCHER, poketch_berry_searcher},
    {POKETCH_APPID_COLORCHANGER, poketch_color_changer},
    {POKETCH_APPID_CALENDAR, poketch_calendar},
    {POKETCH_APPID_LINKSEARCHER, poketch_link_searcher},
    {POKETCH_APPID_TRAINERCOUNTER, poketch_trainer_counter},
    {POKETCH_APPID_POKEMONHISTORY, poketch_pokemon_history}
};

static PoketchSystem *PoketchSystem_GetFromFieldSystem(void) {
    return FieldSystem_GetPoketchSystem();
}

void PoketchSystem_Create(FieldSystem *fieldSystem, PoketchSystem **poketchSys, BgConfig *bgl, NNSG2dOamManagerInstance *oamManager) {
    PoketchSystem *new_system = Heap_Alloc(sizeof(PoketchSystem));

    if (new_system != nullptr) {
        *poketchSys = new_system;

        new_system->fieldSystem = fieldSystem;
        new_system->poketch = SaveData_GetPoketch();
        new_system->bgl = bgl;
        new_system->oamManager = oamManager;

        if (PoketchSystem_InitInternal(new_system)) {
            new_system->poketchSysPtr = poketchSys;
            new_system->postRenderTask = SysTask_Start(PoketchSystem_PostRender, new_system, 4);

            SysTask_Start(PoketchSystem_MainTask, new_system, 0);
        }
    }
}

void PoketchSystem_StartShutdown(PoketchSystem *poketchSys) {
    if (poketchSys->systemState != POKETCH_SYSTEM_SHUTDOWN && poketchSys->systemState != POKETCH_SYSTEM_UNLOAD) {
        PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_SHUTDOWN);
    }
}

bool PoketchSystem_IsSystemShutdown(PoketchSystem *poketchSys) {
    return poketchSys == nullptr;
}

void PoketchSystem_SendEvent(PoketchSystem *poketchSys, enum PoketchEventID eventID, uint32_t) {
    switch (eventID) {
        case POKETCH_EVENT_SLEEP:
            break;
        case POKETCH_EVENT_PLAYER_MOVED:
            poketchSys->playerMoving = true;
            break;
        case POKETCH_EVENT_PEDOMETER: {
            uint32_t step_count = Poketch_StepCount(poketchSys->poketch);

            if (++step_count > POKETCH_PEDOMETER_MAX) {
                step_count = 0;
            }

            Poketch_SetStepCount(poketchSys->poketch, step_count);
            poketchSys->pedometerUpdated = true;
        }
        break;
        case POKETCH_EVENT_SAVE:
            if (poketchSys->appState == POKETCH_APP_STATE_UPDATE && poketchSys->currAppSave) {
                poketchSys->currAppSave(poketchSys->appSaveData);
            }
            break;
    }
}

bool PoketchSystem_IsTapped(PoketchSystem *poketchSys) {
    return poketchSys->touchingScreen;
}

enum PoketchAppID PoketchSystem_CurrentAppID(PoketchSystem *poketchSys) {
    return poketchSys->loadedAppID;
}

static bool PoketchSystem_InitInternal(PoketchSystem *poketchSys) {
    if (PoketchGraphics_Main(&(poketchSys->taskData), &(poketchSys->constTaskData), poketchSys->oamManager, poketchSys)) {
        poketchSys->systemState = POKETCH_SYSTEM_INIT;
        poketchSys->subState = 0;
        poketchSys->touchingScreen = false;
        poketchSys->playerMoving = false;
        poketchSys->pedometerUpdated = false;
        poketchSys->appChanging = false;
        poketchSys->appStarting = false;
        poketchSys->loadedAppID = POKETCH_APPID_NONE;
        poketchSys->appState = POKETCH_APP_STATE_NONE;
        poketchSys->buttonState = BUTTON_MANAGER_STATE_NULL;
        poketchSys->buttonDir = BUTTON_UP;

        if (PoketchSystem_ButtonInit(poketchSys)) {
            return true;
        }
    }

    return false;
}

static void PoketchSystem_Shutdown(PoketchSystem *poketchSys) {
    SysTask_Done(poketchSys->postRenderTask);

    PoketchSystem_ButtonShutdown(poketchSys);
    PoketchSystem_UnloadApp(poketchSys);
    PoketchGraphics_Close(poketchSys->taskData);
}

typedef void (*const PoketchEvent)(PoketchSystem *poketchSys);

static PoketchEvent sPoketchEvents[] = {
    PoketchEvent_InitApp,
    PoketchEvent_UpdateApp,
    PoketchEvent_OnAppChange,
    PoketchEvent_OnShutdown
};

static void PoketchSystem_MainTask(SysTask *task, void *system) {
    PoketchSystem *poketchSys = (PoketchSystem *) system;

    if (poketchSys->systemState < NELEMS(sPoketchEvents)) {
        if (poketchSys->systemState != POKETCH_SYSTEM_INIT) {
            PoketchSystem_ButtonUpdate(poketchSys);
        }

        sPoketchEvents[poketchSys->systemState](poketchSys);
    } else {
        GF_ASSERT(poketchSys->systemState == POKETCH_SYSTEM_UNLOAD);
        *(poketchSys->poketchSysPtr) = nullptr;

        PoketchSystem_Shutdown(poketchSys);
        Heap_Free(poketchSys);
        SysTask_Done(task);
    }
}

static void PoketchSystem_PostRender(SysTask *, void *system) {
    PoketchSystem *poketchSys = system;

    poketchSys->playerMoving = false;
    poketchSys->pedometerUpdated = false;
}

static void PoketchSystem_SetState(PoketchSystem *poketchSys, uint32_t state) {
    poketchSys->systemState = state;
    poketchSys->subState = 0;
}

static void PoketchEvent_InitApp(PoketchSystem *poketchSys) {
    switch (poketchSys->subState) {
        case 0:
            PoketchGraphics_StartTask(poketchSys->taskData, TASK_SETUP_BACKGROUND);
            poketchSys->subState++;
            break;
        case 1:
            if (PoketchGraphics_TaskIsNotActive(poketchSys->taskData, TASK_SETUP_BACKGROUND)) {
                uint32_t app_ID = Poketch_CurrentAppID(poketchSys->poketch);

                PoketchSystem_LoadApp(poketchSys, app_ID);
                PoketchSystem_InitApp(poketchSys, app_ID);

                poketchSys->subState++;
            }
            break;
        case 2:
            if (PoketchSystem_IsAppInitialized(poketchSys) == false) {
                break;
            }

            PoketchGraphics_StartTask(poketchSys->taskData, TASK_REVEAL_SCREEN_1);
            poketchSys->subState++;
        case 3:
            if (PoketchGraphics_TaskIsNotActive(poketchSys->taskData, TASK_REVEAL_SCREEN_1)) {
                PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_UPDATE);
            }
    }
}

static void PoketchEvent_UpdateApp(PoketchSystem *poketchSys) {
    switch (poketchSys->subState) {
        case 0:
            if (PoketechSystem_IsRunningTask(poketchSys)) {
                return;
            }

            switch (poketchSys->buttonState) {
                case BUTTON_MANAGER_STATE_TAP:
                case BUTTON_MANAGER_STATE_TIMER0:
                    poketchSys->skipApp = false;
                    poketchSys->appChanging = true;
                    PoketchGraphics_StartTask(poketchSys->taskData, TASK_CONCEAL_SCREEN);
                    poketchSys->subState++;
                    break;
            }
            break;
        case 1:
            if (poketchSys->buttonState == BUTTON_MANAGER_STATE_TAP || poketchSys->buttonState == BUTTON_MANAGER_STATE_TIMER0) {
                poketchSys->skipApp = true;
            }

            if (PoketchGraphics_NoActiveTasks(poketchSys->taskData)) {
                if (poketchSys->buttonDir == BUTTON_UP) {
                    poketchSys->constTaskData.lastAppID = Poketch_DecrementAppID(poketchSys->poketch);
                } else {
                    poketchSys->constTaskData.lastAppID = Poketch_IncrementAppID(poketchSys->poketch);
                }

                if (poketchSys->skipApp) {
                    PoketchGraphics_StartTask(poketchSys->taskData, TASK_LOAD_APP_COUNTER);
                    poketchSys->appSkipTimer = 30;
                    poketchSys->skipApp = false;
                    poketchSys->subState = 4;
                } else {
                    poketchSys->appSkipTimer = 3;
                    poketchSys->subState = 2;
                }
            }
            break;
        case 2:
            if (poketchSys->buttonState == BUTTON_MANAGER_STATE_TAP || poketchSys->buttonState == BUTTON_MANAGER_STATE_TIMER0) {
                PoketchGraphics_StartTask(poketchSys->taskData, TASK_LOAD_APP_COUNTER);
                poketchSys->appSkipTimer = 30;
                poketchSys->skipApp = false;
                poketchSys->subState = 4;
                break;
            }

            if (poketchSys->appSkipTimer) {
                poketchSys->appSkipTimer--;
            } else {
                PoketchSystem_ShutdownApp(poketchSys);
                poketchSys->subState = 3;
            }
            break;
        case 3:
            if (PoketchSystem_IsAppShutdown(poketchSys)) {
                PoketchSystem_UnloadApp(poketchSys);
                PoketchMemory_ResetActiveAppID();
                PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_CHANGE_APP);
            }
            break;
        case 4:
            if (poketchSys->buttonState == BUTTON_MANAGER_STATE_TAP || poketchSys->buttonState == BUTTON_MANAGER_STATE_TIMER0) {
                if (poketchSys->buttonDir == BUTTON_UP) {
                    poketchSys->constTaskData.lastAppID = Poketch_DecrementAppID(poketchSys->poketch);
                } else {
                    poketchSys->constTaskData.lastAppID = Poketch_IncrementAppID(poketchSys->poketch);
                }

                poketchSys->appSkipTimer = 30;
                PoketchGraphics_StartTask(poketchSys->taskData, TASK_UPDATE_APP_COUNTER);
                break;
            }

            if (poketchSys->appSkipTimer) {
                poketchSys->appSkipTimer--;
            } else {
                PoketchGraphics_StartTask(poketchSys->taskData, TASK_UNLOAD_APP_COUNTER);
                PoketchSystem_ShutdownApp(poketchSys);
                poketchSys->subState = 3;
            }
            break;
    }
}

static void PoketchEvent_OnAppChange(PoketchSystem *poketchSys) {
    switch (poketchSys->subState) {
        case 0: {
            poketchSys->appStarting = true;
            enum PoketchAppID appID = Poketch_CurrentAppID(poketchSys->poketch);

            PoketchSystem_LoadApp(poketchSys, appID);
            PoketchSystem_InitApp(poketchSys, appID);

            poketchSys->subState++;
        }
        break;
        case 1:
            if (PoketchSystem_IsAppInitialized(poketchSys)) {
                PoketchGraphics_StartTask(poketchSys->taskData, TASK_REVEAL_SCREEN_2);
                poketchSys->subState++;
            }
            break;
        case 2:
            if (PoketchGraphics_TaskIsNotActive(poketchSys->taskData, TASK_REVEAL_SCREEN_2)) {
                poketchSys->appChanging = false;
                poketchSys->appStarting = false;
                PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_UPDATE);
            }
            break;
    }
}

static void PoketchEvent_OnShutdown(PoketchSystem *poketchSys) {
    switch (poketchSys->subState) {
        case 0:
            switch (poketchSys->appState) {
                case 1:
                    poketchSys->subState = 1;
                    break;
                case 2:
                    PoketchSystem_ShutdownApp(poketchSys);
                    poketchSys->subState = 2;
                    break;
                case 3:
                case 0:
                    poketchSys->subState = 2;
                    break;
            }
            break;
        case 1:
            if (PoketchSystem_IsAppInitialized(poketchSys)) {
                PoketchSystem_ShutdownApp(poketchSys);
                poketchSys->subState = 2;
            }
            break;
        case 2:
            if (PoketchSystem_IsAppShutdown(poketchSys)) {
                PoketchGraphics_StartTask(poketchSys->taskData, TASK_FREE_TILEMAP);
                poketchSys->subState = 3;
            }
            break;
        case 3:
            if (PoketchGraphics_NoActiveTasks(poketchSys->taskData)) {
                PoketchSystem_UnloadApp(poketchSys);
                PoketchSystem_SetState(poketchSys, POKETCH_SYSTEM_UNLOAD);
            }
            break;
    }
}

static void PoketchSystem_LoadApp(PoketchSystem *poketchSys, int appID) {
    GF_ASSERT(appID >= 0 && appID < NELEMS(sAppOverlayIDs));

    if (poketchSys->loadedAppID == POKETCH_APPID_NONE) {
        for (int i = 0; i < NELEMS(sAppOverlayIDs); i++) {
            if (sAppOverlayIDs[i].appID == appID) {
                Overlay_LoadByID(sAppOverlayIDs[i].overlayID);
                poketchSys->loadedAppID = appID;
                poketchSys->loadedAppOverlayID = sAppOverlayIDs[i].overlayID;
                break;
            }
        }
    }
}

static void PoketchSystem_UnloadApp(PoketchSystem *poketchSys) {
    if (poketchSys->loadedAppID != POKETCH_APPID_NONE) {
        Overlay_UnloadByID(poketchSys->loadedAppOverlayID);
        poketchSys->loadedAppID = POKETCH_APPID_NONE;
    }
}

static void PoketchSystem_InitApp(PoketchSystem *poketchSys, uint32_t) {
    GF_ASSERT(poketchSys->appState == POKETCH_APP_STATE_NONE);

    poketchSys->currAppInit(&(poketchSys->appData), poketchSys, poketchSys->bgl, poketchSys->loadedAppID);
    poketchSys->appState = POKETCH_APP_STATE_INIT;
}

static bool PoketchSystem_IsAppInitialized(PoketchSystem *poketchSys) {
    return poketchSys->appState == POKETCH_APP_STATE_UPDATE;
}

static void PoketchSystem_ShutdownApp(PoketchSystem *poketchSys) {
    GF_ASSERT(poketchSys->appState == POKETCH_APP_STATE_UPDATE);

    poketchSys->currAppShutdown(poketchSys->appData);
    poketchSys->appState = POKETCH_APP_STATE_SHUTDOWN;
}

static bool PoketchSystem_IsAppShutdown(PoketchSystem *poketchSys) {
    return poketchSys->appState == POKETCH_APP_STATE_NONE;
}

void PoketchSystem_SetAppFunctions(PoketchAppInitFunction appInit, PoketchAppShutdownFunction appShutdown) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    poketchSys->currAppInit = appInit;
    poketchSys->currAppShutdown = appShutdown;
    poketchSys->currAppSave = nullptr;
}

void PoketchSystem_NotifyAppLoaded(PoketchSystem *poketchSys) {
    GF_ASSERT(poketchSys->appState == POKETCH_APP_STATE_INIT);
    poketchSys->appState = POKETCH_APP_STATE_UPDATE;
}

void PoketchSystem_NotifyAppUnloaded(PoketchSystem *poketchSys) {
    GF_ASSERT(poketchSys->appState == POKETCH_APP_STATE_SHUTDOWN);
    poketchSys->appState = POKETCH_APP_STATE_NONE;
}

void PoketchSystem_SetSaveFunction(PoketchAppSaveFunction saveFunction, void *saveData) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    poketchSys->currAppSave = saveFunction;
    poketchSys->appSaveData = saveData;
}

static const TouchScreenHitTable sMainPoketchButtons[] = {
    [POKETCH_SYSTEM_MAIN_BUTTON_UP] = {POKETCH_BUTTON_TOP_MIN_Y, POKETCH_BUTTON_TOP_MAX_Y, POKETCH_BUTTON_TOP_MIN_X, POKETCH_BUTTON_TOP_MAX_X}, // Top button
    [POKETCH_SYSTEM_MAIN_BUTTON_DOWN] = {POKETCH_BUTTON_BOTTOM_MIN_Y, POKETCH_BUTTON_BOTTOM_MAX_Y, POKETCH_BUTTON_BOTTOM_MIN_X, POKETCH_BUTTON_BOTTOM_MAX_X},
    // Bottom Button
    [POKETCH_SYSTEM_MAIN_BUTTON_SCREEN] = {POKETCH_SCREEN_MIN_Y, POKETCH_SCREEN_MAX_Y, POKETCH_SCREEN_MIN_X, POKETCH_SCREEN_MAX_X} // Screen
};

static bool PoketchSystem_ButtonInit(PoketchSystem *poketchSys) {
    poketchSys->buttonManager = PoketchButtonManager_New(sMainPoketchButtons, NELEMS(sMainPoketchButtons), PoketchSystem_OnButtonEvent, poketchSys);

    if (poketchSys->buttonManager != nullptr) {
        PoketchButtonManager_SetButtonTimer(poketchSys->buttonManager, POKETCH_SYSTEM_MAIN_BUTTON_UP, 0, 7);
        poketchSys->nextBtnTask = POKETCH_EMPTY_TASK;
        poketchSys->lastBtnReleaseTask = POKETCH_EMPTY_TASK;
        return true;
    }

    return false;
}

static void PoketchSystem_ButtonShutdown(PoketchSystem *poketchSys) {
    PoketchButtonManager_Free(poketchSys->buttonManager);
}

static void PoketchSystem_ButtonUpdate(PoketchSystem *poketchSys) {
    poketchSys->buttonState = BUTTON_MANAGER_STATE_NULL;
    PoketchButtonManager_Update(poketchSys->buttonManager);
}

static void PoketchSystem_OnButtonEvent(uint32_t buttonID, uint32_t buttonEvent, uint32_t touchEvent, void *system) {
    PoketchSystem *poketchSys = (PoketchSystem *) system;

    if (PoketechSystem_IsRunningTask(poketchSys) == false) {
        switch (touchEvent) {
            case BUTTON_TOUCH_PRESSED:
                poketchSys->touchingScreen = true;
                break;
            case BUTTON_TOUCH_RELEASED:
                poketchSys->touchingScreen = false;
                break;
        }
    } else {
        poketchSys->touchingScreen = false;
    }

    if (buttonID == POKETCH_SYSTEM_MAIN_BUTTON_SCREEN) {
        if (PoketechSystem_IsRunningTask(poketchSys) && touchEvent == BUTTON_TOUCH_PRESSED) {
            Sound_PlayEffect(SEQ_SE_DP_BEEP_sseq);
        }
    } else {
        uint32_t taskId = POKETCH_EMPTY_TASK;

        switch (touchEvent) {
            case BUTTON_TOUCH_RELEASED:
                taskId = (buttonID == POKETCH_SYSTEM_MAIN_BUTTON_UP) ? TASK_UP_PRESSED : TASK_DOWN_PRESSED;
                break;
            case BUTTON_TOUCH_PRESSED:
                if (PoketechSystem_IsRunningTask(poketchSys) || poketchSys->appStarting) {
                    taskId = (buttonID == POKETCH_SYSTEM_MAIN_BUTTON_UP) ? TASK_UP_HALF_PRESSED : TASK_DOWN_HALF_PRESSED;
                    buttonEvent = BUTTON_MANAGER_STATE_NULL;
                } else {
                    taskId = (buttonID == POKETCH_SYSTEM_MAIN_BUTTON_UP) ? TASK_UP_RELEASED : TASK_DOWN_RELEASED;
                }
                break;
        }

        if (poketchSys->nextBtnTask != POKETCH_EMPTY_TASK) {
            uint32_t tmpTaskId = taskId;

            taskId = poketchSys->nextBtnTask;
            poketchSys->nextBtnTask = tmpTaskId;
        }

        if (taskId != POKETCH_EMPTY_TASK) {
            if (PoketchSystem_StartTaskIfNotActive(poketchSys->taskData, taskId)) {
                if ((taskId == TASK_UP_HALF_PRESSED) || (taskId == TASK_UP_RELEASED) || (taskId == TASK_DOWN_HALF_PRESSED) || (taskId == TASK_DOWN_RELEASED)) {
                    poketchSys->lastBtnReleaseTask = taskId;
                }
            }
        }

        switch (buttonEvent) {
            case BUTTON_MANAGER_STATE_TIMER0:
                PoketchButtonManager_ResetButtonState(poketchSys->buttonManager, 0);
                break;
            case BUTTON_MANAGER_STATE_TAP:
                if (poketchSys->lastBtnReleaseTask == TASK_UP_HALF_PRESSED || poketchSys->lastBtnReleaseTask == TASK_DOWN_HALF_PRESSED) {
                    buttonEvent = BUTTON_MANAGER_STATE_NULL;
                }
                break;
            case BUTTON_MANAGER_STATE_DRAGGING:
                if (poketchSys->lastBtnReleaseTask == TASK_UP_RELEASED || poketchSys->lastBtnReleaseTask == TASK_DOWN_RELEASED) {
                    buttonEvent = BUTTON_MANAGER_STATE_TAP;
                }
                break;
        }

        poketchSys->buttonState = buttonEvent;
        poketchSys->buttonDir = (buttonID == POKETCH_SYSTEM_MAIN_BUTTON_UP) ? BUTTON_UP : BUTTON_DOWN;
    }
}

static bool PoketchSystem_StartTaskIfNotActive(PoketchGraphics_TaskData *taskData, uint32_t taskId) {
    for (uint32_t i = 0; i < 6; i++) {
        if (PoketchGraphics_TaskIsNotActive(taskData, taskId) == false) {
            return false;
        }
    }

    PoketchGraphics_StartTask(taskData, taskId);
    return true;
}

PoketchGraphics_TaskData *PoketchSystem_GetTaskData(void) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();
    return poketchSys->taskData;
}

void PoketchSystem_PlaySoundEffect(uint32_t soundID) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    if ((poketchSys->appChanging == false) && (PoketechSystem_IsRunningTask(poketchSys) == false)) {
        Sound_PlayEffect(soundID);
    }
}

void PoketchSystem_PlayCry(uint32_t species, uint32_t form) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    if (poketchSys->appChanging == false && PoketechSystem_IsRunningTask(poketchSys) == false) {
        Sound_PlayPokemonCry(species, form);
    }
}

static inline bool PoketchSystem_InsideScreenBounds(uint32_t x, uint32_t y) {
    if ((uint32_t) (x - POKETCH_SCREEN_MIN_X) < (uint32_t) (POKETCH_SCREEN_MAX_X - POKETCH_SCREEN_MIN_X) & (uint32_t) (y - POKETCH_SCREEN_MIN_Y) < (uint32_t) (
            POKETCH_SCREEN_MAX_Y - POKETCH_SCREEN_MIN_Y)) {
        return true;
    }

    return false;
}

bool PoketchSystem_GetDisplayHeldCoords(uint32_t *x, uint32_t *y) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    if (!poketchSys->appChanging
        && !PoketechSystem_IsRunningTask(poketchSys)
        && TouchScreen_GetHoldState(x, y)) {
        return PoketchSystem_InsideScreenBounds(*x, *y);
    }

    return false;
}

bool PoketchSystem_GetDisplayTappedCoords(uint32_t *x, uint32_t *y) {
    PoketchSystem *poketchSys = PoketchSystem_GetFromFieldSystem();

    if (!poketchSys->appChanging
        && !PoketechSystem_IsRunningTask(poketchSys)
        && TouchScreen_GetTapState(x, y)) {
        return PoketchSystem_InsideScreenBounds(*x, *y);
    }

    return false;
}

bool PoketechSystem_IsRunningTask(const PoketchSystem *poketchSys) {
    return FieldSystem_IsRunningTask(poketchSys->fieldSystem);
}

void PoketechSystem_UpdateButtonManager(const PoketchSystem *poketchSys, PoketchButtonManager *buttonManager) {
    if (PoketechSystem_IsRunningTask(poketchSys) == false && poketchSys->appChanging == false) {
        PoketchButtonManager_Update(buttonManager);
    }
}

bool PoketchSystem_IsPlayerMoving(const PoketchSystem *poketchSys) {
    return poketchSys->playerMoving;
}

bool PoketchSystem_PedometerUpdated(const PoketchSystem *poketchSys) {
    return poketchSys->pedometerUpdated;
}

FieldSystem *PoketchSystem_GetFieldSystem(const PoketchSystem *poketchSys) {
    return poketchSys->fieldSystem;
}

Poketch *PoketchSystem_GetPoketchData(const PoketchSystem *poketchSys) {
    return poketchSys->poketch;
}

int PoketchSystem_GetBorderColor(const PoketchSystem *poketchSys) {
    if (TrainerInfo_Gender() == GENDER_FEMALE) {
        return POKETCH_BORDER_PINK;
    } else {
        return POKETCH_BORDER_BLUE;
    }
}
