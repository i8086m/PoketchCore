#ifndef POKEPLATINUM_POKETCH_SYSTEM_H
#define POKEPLATINUM_POKETCH_SYSTEM_H

#include "poketch/poketch_button.h"
#include "platinum/field/field_system_decl.h"

#include "platinum/bg_window.h"
#include "platinum/overlays.h"
#include "platinum/poketch.h"
#include "poketch/poketch_graphics_task_structs.h"
#include "platinum/sys_task_manager.h"
#include "nitro/g2d/g2d_OAM.h"

#define POKETCH_PEDOMETER_MAX 99999

#define POKETCH_SCREEN_MIN_X 16
#define POKETCH_SCREEN_MAX_X 207

#define POKETCH_SCREEN_MIN_Y 16
#define POKETCH_SCREEN_MAX_Y 175

#define POKETCH_BUTTON_TOP_MIN_X 224
#define POKETCH_BUTTON_TOP_MAX_X 255

#define POKETCH_BUTTON_TOP_MIN_Y 32
#define POKETCH_BUTTON_TOP_MAX_Y 96

#define POKETCH_BUTTON_BOTTOM_MIN_X 224
#define POKETCH_BUTTON_BOTTOM_MAX_X 255

#define POKETCH_BUTTON_BOTTOM_MIN_Y 96
#define POKETCH_BUTTON_BOTTOM_MAX_Y 160

#define INSIDE_POKETCH_SCREEN(x, y) (((x - POKETCH_SCREEN_MIN_X) < (POKETCH_SCREEN_MAX_X - POKETCH_SCREEN_MIN_X)) & ((y - POKETCH_SCREEN_MIN_Y) < (POKETCH_SCREEN_MAX_Y - POKETCH_SCREEN_MIN_Y)))

enum ButtonDir {
    BUTTON_UP = 0,
    BUTTON_DOWN,
};

enum PoketchMainButton {
    POKETCH_SYSTEM_MAIN_BUTTON_UP = 0,
    POKETCH_SYSTEM_MAIN_BUTTON_DOWN,
    POKETCH_SYSTEM_MAIN_BUTTON_SCREEN,
};

enum PoketchSystemState {
    POKETCH_SYSTEM_INIT = 0,
    POKETCH_SYSTEM_UPDATE,
    POKETCH_SYSTEM_CHANGE_APP,
    POKETCH_SYSTEM_SHUTDOWN,
    POKETCH_SYSTEM_UNLOAD
};

enum PoketchAppState {
    POKETCH_APP_STATE_NONE = 0,
    POKETCH_APP_STATE_INIT,
    POKETCH_APP_STATE_UPDATE,
    POKETCH_APP_STATE_SHUTDOWN
};

enum PoketchBorderColor {
    POKETCH_BORDER_PINK = 0,
    POKETCH_BORDER_BLUE
};

enum PoketchEventID {
    POKETCH_EVENT_SLEEP = 0,
    POKETCH_EVENT_PLAYER_MOVED,

    POKETCH_EVENT_SAVE = 4,
    POKETCH_EVENT_PEDOMETER,
};

typedef struct PoketchSystem PoketchSystem;

typedef bool (*PoketchAppInitFunction)(void **app, PoketchSystem *poketchSys, BgConfig *bgl, uint32_t appID);

typedef void (*PoketchAppShutdownFunction)(void *app);

typedef void (*PoketchAppSaveFunction)(void *app);

struct PoketchSystem {
    uint8_t systemState;
    uint8_t subState; // each systemState has its own sub-state machine, they all share this variable
    uint8_t appState;
    uint8_t touchingScreen;
    uint8_t playerMoving;
    uint8_t appChanging;
    uint8_t appStarting;
    uint8_t pedometerUpdated;
    uint32_t buttonState;
    bool skipApp;
    uint32_t appSkipTimer;
    enum PoketchAppID loadedAppID;
    FSOverlayID loadedAppOverlayID;
    PoketchGraphics_TaskData *taskData;
    PoketchGraphics_ConstTaskData constTaskData;
    void *appData;
    PoketchButtonManager *buttonManager;
    uint32_t nextBtnTask;
    uint32_t lastBtnReleaseTask;
    PoketchSystem **poketchSysPtr;
    SysTask *postRenderTask;

    PoketchAppInitFunction currAppInit;
    PoketchAppShutdownFunction currAppShutdown;
    PoketchAppSaveFunction currAppSave;
    void *appSaveData;

    BgConfig *bgl;
    NNSG2dOamManagerInstance *oamManager;

    Poketch *poketch;
    FieldSystem *fieldSystem;
    enum ButtonDir buttonDir;
};

void PoketchSystem_Create(FieldSystem *fieldSystem, PoketchSystem **poketchSys, BgConfig *bgl, NNSG2dOamManagerInstance *oamManager);

void PoketchSystem_StartShutdown(PoketchSystem *poketchSys);

bool PoketchSystem_IsSystemShutdown(PoketchSystem *poketchSys);

void PoketchSystem_SendEvent(PoketchSystem *poketchSys, enum PoketchEventID eventID, uint32_t);

bool PoketchSystem_IsTapped(PoketchSystem *poketchSys);

enum PoketchAppID PoketchSystem_CurrentAppID(PoketchSystem *poketchSys);

void PoketchSystem_SetAppFunctions(PoketchAppInitFunction initFunction, PoketchAppShutdownFunction shutdownFunction);

void PoketchSystem_NotifyAppLoaded(PoketchSystem *poketchSys);

void PoketchSystem_NotifyAppUnloaded(PoketchSystem *poketchSys);

void PoketchSystem_SetSaveFunction(PoketchAppSaveFunction saveFunction, void *saveData);

PoketchGraphics_TaskData *PoketchSystem_GetTaskData(void);

void PoketchSystem_PlaySoundEffect(uint32_t soundID);

void PoketchSystem_PlayCry(uint32_t species, uint32_t form);

bool PoketchSystem_GetDisplayHeldCoords(uint32_t *x, uint32_t *y);

bool PoketchSystem_GetDisplayTappedCoords(uint32_t *x, uint32_t *y);

bool PoketechSystem_IsRunningTask(const PoketchSystem *poketchSys);

void PoketechSystem_UpdateButtonManager(const PoketchSystem *poketchSys, PoketchButtonManager *buttonManager);

bool PoketchSystem_IsPlayerMoving(const PoketchSystem *poketchSys);

bool PoketchSystem_PedometerUpdated(const PoketchSystem *poketchSys);

FieldSystem *PoketchSystem_GetFieldSystem(const PoketchSystem *poketchSys);

Poketch *PoketchSystem_GetPoketchData(const PoketchSystem *poketchSys);

int PoketchSystem_GetBorderColor(const PoketchSystem *poketchSys);

#endif // POKEPLATINUM_POKETCH_SYSTEM_H
