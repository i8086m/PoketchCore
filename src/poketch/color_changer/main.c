#include "nitro/nitro.h"

#include "poketch/color_changer/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchColorChanger {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint8_t currentColor;
    ColorChangerData colorData;
    ColorChangerGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
} PoketchColorChanger;

typedef bool (*StateFunc)(PoketchColorChanger *);

enum ColorChangerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void ColorChanger_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchColorChanger *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchColorChanger *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchColorChanger *appData, enum ColorChangerState newState);

static bool State_LoadApp(PoketchColorChanger *appData);

static bool State_UpdateApp(PoketchColorChanger *appData);

static bool State_UnloadApp(PoketchColorChanger *appData);

static bool CheckColorChanged(PoketchColorChanger *appData);

void ColorChanger_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchColorChanger *colorChanger = Heap_Alloc(sizeof(PoketchColorChanger));

    if (colorChanger != nullptr) {
        if (Init(colorChanger, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, colorChanger, 1) != nullptr) {
                *appData = colorChanger;
                return true;
            }
        }

        Heap_Free(colorChanger);
    }

    return false;
}

static bool Init(PoketchColorChanger *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->colorData.color = Poketch_CurrentScreenColor(appData->poketch);
    appData->currentColor = appData->colorData.color;

    if (PoketchColorChangerGraphics_New(&appData->graphics, &appData->colorData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->poketchSys = poketchSys;
        return true;
    }

    return false;
}

static void Free(PoketchColorChanger *appData) {
    PoketchColorChangerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchColorChanger *colorChanger = appData;

    if (colorChanger->state < NELEMS(stateFuncs)) {
        if (stateFuncs[colorChanger->state](colorChanger)) {
            PoketchSystem *ps = colorChanger->poketchSys;
            Free(colorChanger);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchColorChanger *) appData)->shouldExit = true;
}

static void ChangeState(PoketchColorChanger *appData, enum ColorChangerState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchColorChanger *appData) {
    switch (appData->subState) {
        case 0:
            PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchColorChanger_TaskIsNotActive(appData->graphics, COLOR_CHANGER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchColorChanger *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (CheckColorChanged(appData)) {
                PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_UPDATE_COLOR);
                appData->subState++;
            }
            break;
        case 1:
            if (PoketchColorChanger_TaskIsNotActive(appData->graphics, COLOR_CHANGER_GRAPHICS_UPDATE_COLOR)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool CheckColorChanged(PoketchColorChanger *appData) {
    if (!PoketechSystem_IsRunningTask(appData->poketchSys)) {
        uint32_t x, y;

        if (TouchScreen_GetHoldState(&x, &y)) {
            if (136 <= y && y < 160 && 48 <= x && x < 184) {
                uint32_t newColor = (x - 48) / COLOR_SLIDER_WIDTH;

                if (newColor >= POKETCH_SCREEN_COLOR_MAX) {
                    newColor = POKETCH_SCREEN_COLOR_MAX - 1;
                }

                if (newColor != appData->currentColor) {
                    appData->colorData.color = newColor;
                    appData->currentColor = newColor;
                    Poketch_SetScreenColor(appData->poketch, newColor);
                    return true;
                }
            }
        }
    }

    return false;
}

static bool State_UnloadApp(PoketchColorChanger *appData) {
    switch (appData->subState) {
        case 0:
            PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchColorChangerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
