#include "nitro/nitro.h"


#include "poketch/daycare_checker/graphics.h"
#include "poketch/poketch_system.h"
#include "platinum/daycare.h"

#include "platinum/bg_window.h"
#include "platinum/daycare_save.h"
#include "platinum/heap.h"
#include "platinum/pokemon.h"
#include "platinum/pokemon_icon.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchDaycare {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    DaycareStatus daycareStatus;
    DaycareCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    Daycare *daycareSaveData;
} PoketchDaycareChecker;

typedef bool (*StateFunc)(PoketchDaycareChecker *);

enum DaycareCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void DaycareChecker_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchDaycareChecker *appData);

static void Task_Main(SysTask *task, void *appData);

static void Exit(void *appData);

static void ChangeState(PoketchDaycareChecker *appData, uint32_t newState);

static bool State_LoadApp(PoketchDaycareChecker *appData);

static bool State_UpdateApp(PoketchDaycareChecker *appData);

static bool State_UnloadApp(PoketchDaycareChecker *appData);

static bool ScreenIsPressed(PoketchDaycareChecker *appData);

static void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);

void DaycareChecker_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchDaycareChecker *daycareApp = Heap_Alloc(sizeof(PoketchDaycareChecker));

    if (daycareApp != nullptr) {
        if (Init(daycareApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, daycareApp, 1) != nullptr) {
                *appData = daycareApp;
                return true;
            }
        }
        Heap_Free(daycareApp);
    }
    return false;
}

static bool Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    appData->daycareSaveData = SaveData_GetDaycare();

    LoadDaycareSummary(&appData->daycareStatus, appData->daycareSaveData);

    if (PoketchDaycareCheckerGraphics_New(&appData->graphics, &appData->daycareStatus, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchDaycareChecker *appData) {
    PoketchDaycareCheckerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchDaycareChecker *daycareChecker = appData;

    if (daycareChecker->state < NELEMS(stateFuncs)) {
        if (stateFuncs[daycareChecker->state](daycareChecker)) {
            PoketchSystem *ps = daycareChecker->poketchSys;
            Free(daycareChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchDaycareChecker *) appData)->shouldExit = true;
}

static void ChangeState(PoketchDaycareChecker *appData, uint32_t newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchDaycareChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchDaycareCheckerGraphics_TaskIsNotActive(appData->graphics, DAYCARE_CHECKER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchDaycareChecker *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (ScreenIsPressed(appData)) {
                LoadDaycareSummary(&appData->daycareStatus, appData->daycareSaveData);
                PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_RELOAD);
                appData->subState++;
            }
            break;
        case 1:
            if (PoketchDaycareCheckerGraphics_TaskIsNotActive(appData->graphics, DAYCARE_CHECKER_GRAPHICS_RELOAD)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchDaycareChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchDaycareCheckerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static bool ScreenIsPressed(PoketchDaycareChecker *apData) {
    if (PoketechSystem_IsRunningTask(apData->poketchSys) == false) {
        uint32_t x, y;

        if (TouchScreen_GetTapState(&x, &y)) {
            if (INSIDE_POKETCH_SCREEN(x, y)) {
                return true;
            }
        }
    }

    return false;
}

static void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare) {
    DaycareMon *daycareMon;
    BoxPokemon *boxMon;
    bool reencrypt;

    daycareStatus->numMons = Daycare_CountMons(daycare);
    daycareStatus->hasEgg = Daycare_HasEgg(daycare);

    for (int slot = 0; slot < daycareStatus->numMons; slot++) {
        daycareMon = Daycare_GetDaycareMon(daycare, slot);
        boxMon = DaycareMon_GetBoxMon(daycareMon);
        reencrypt = BoxPokemon_EnterDecryptionContext(boxMon);

        daycareStatus->iconSpriteIndices[slot] = BoxPokemon_IconSpriteIndex(boxMon);
        daycareStatus->species[slot] = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, nullptr);
        daycareStatus->forms[slot] = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, nullptr);
        daycareStatus->levels[slot] = DaycareMon_GiveExperience(daycareMon);
        daycareStatus->genders[slot] = BoxPokemon_GetGender(boxMon);

        BoxPokemon_ExitDecryptionContext(boxMon, reencrypt);
    }
}
