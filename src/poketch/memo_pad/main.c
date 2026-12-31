#include "nitro/nitro.h"
#include <string.h>

#include "poketch/memo_pad/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchMemoPad {
    uint8_t activeTask;
    uint8_t taskFuncState;
    uint8_t shouldExit;
    uint8_t currentlyDrawing;
    uint32_t unused;
    MemoPadData padData;
    MemoPadGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
} PoketchMemoPad;

typedef bool (*StateFunc)(PoketchMemoPad *);

enum MemoPadState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void MemoPad_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchMemoPad *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchMemoPad *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchMemoPad *appData, uint32_t newState);

static bool State_LoadApp(PoketchMemoPad *appData);

static bool State_UpdateApp(PoketchMemoPad *appData);

static bool State_UnloadApp(PoketchMemoPad *appData);

static bool GetTouchStartLocation(PoketchMemoPad *appData);

static bool GetTouchContinueLocation(PoketchMemoPad *appData);

static void UpdatePixelsOnPath(PoketchMemoPad *appData, uint32_t x, uint32_t y, uint32_t endX, uint32_t endY);

void MemoPad_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchMemoPad *memoPadApp = Heap_Alloc(sizeof(PoketchMemoPad));

    if (memoPadApp != nullptr) {
        if (Init(memoPadApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, memoPadApp, 1) != nullptr) {
                *appData = memoPadApp;
                return true;
            }
        }
        Heap_Free(memoPadApp);
    }
    return false;
}

static bool Init(PoketchMemoPad *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sHitTableMemoPad[] = {
        {.rect = {.top = 24, .bottom = 88, .left = 180, .right = 204}},
        {.rect = {.top = 104, .bottom = 168, .left = 180, .right = 204}}
    };

    memset(appData->padData.pixels, 0, sizeof(uint8_t) * (MEMO_PAD_WIDTH * MEMO_PAD_HEIGHT));

    appData->padData.appID = appID;
    appData->padData.pencilActive = true;

    if (MemoPadGraphics_New(&appData->graphics, &appData->padData, bgConfig)) {
        appData->activeTask = STATE_LOAD_APP;
        appData->taskFuncState = 0;
        appData->shouldExit = false;
        appData->currentlyDrawing = false;
        appData->buttonManager = PoketchButtonManager_New(sHitTableMemoPad, NELEMS(sHitTableMemoPad), ButtonCallback, appData);
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchMemoPad *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    MemoPadGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchMemoPad *memoPad = appData;

    if (memoPad->activeTask < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(memoPad->poketchSys, memoPad->buttonManager);

        if (stateFuncs[memoPad->activeTask](memoPad)) {
            PoketchSystem *ps = memoPad->poketchSys;
            Free(memoPad);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchMemoPad *memoPad = appData;

    if (touchState == 1) {
        if (((memoPad->padData.pencilActive == true) && (buttonID == 0)) || ((memoPad->padData.pencilActive == false) && (buttonID == 1))) {
            memoPad->padData.pencilActive ^= 1;
            PoketchMemoPadGraphics_StartTask(memoPad->graphics, MEMO_PAD_GRAPHICS_CHANGE_TOOL);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchMemoPad *) appData)->shouldExit = true;
}

static void ChangeState(PoketchMemoPad *appData, uint32_t taskID) {
    if (appData->shouldExit == false) {
        appData->activeTask = taskID;
    } else {
        appData->activeTask = STATE_SHUTDOWN;
    }

    appData->taskFuncState = 0;
}

static bool State_LoadApp(PoketchMemoPad *appData) {
    switch (appData->taskFuncState) {
        case 0:
            PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_INIT);
            appData->taskFuncState++;
            break;
        case 1:
            if (PoketchMemoPadGraphics_TaskIsNotActive(appData->graphics, MEMO_PAD_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchMemoPad *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
    }

    switch (appData->taskFuncState) {
        case 0:
            if (PoketechSystem_IsRunningTask(appData->poketchSys)) {
                break;
            }

            if (appData->currentlyDrawing) {
                uint32_t prevX, prevY;

                prevX = appData->padData.x;
                prevY = appData->padData.y;

                if (GetTouchContinueLocation(appData)) {
                    UpdatePixelsOnPath(appData, prevX, prevY, appData->padData.x, appData->padData.y);
                } else {
                    appData->currentlyDrawing = false;
                }
            } else {
                if (GetTouchStartLocation(appData)) {
                    PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_UPDATE_CONTENT);
                    appData->currentlyDrawing = true;
                }
            }
            break;
    }

    return false;
}

static bool GetTouchStartLocation(PoketchMemoPad *appData) {
    uint32_t x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if (((x - POKETCH_SCREEN_MIN_X) < (2 * MEMO_PAD_WIDTH)) & ((y - POKETCH_SCREEN_MIN_Y) < (2 * MEMO_PAD_HEIGHT))) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            appData->padData.pixels[x][y] = appData->padData.pencilActive;
            appData->padData.x = x;
            appData->padData.y = y;

            return true;
        }
    }

    return false;
}

static bool GetTouchContinueLocation(PoketchMemoPad *appData) {
    uint32_t x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if (((x - POKETCH_SCREEN_MIN_X) < (2 * MEMO_PAD_WIDTH)) & ((y - POKETCH_SCREEN_MIN_Y) < (2 * MEMO_PAD_HEIGHT))) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            appData->padData.x = x;
            appData->padData.y = y;

            return true;
        }
    }

    return false;
}

static void ErasePixelsAroundPoint(PoketchMemoPad *appData, uint32_t x, uint32_t y) {
    int i, j, left, top, right, bottom;

    left = x - (ERASER_SIZE / 2);
    if (left < 0) {
        left = 0;
    }

    top = y - (ERASER_SIZE / 2);
    if (top < 0) {
        top = 0;
    }

    right = x + (ERASER_SIZE / 2);
    if (right >= MEMO_PAD_WIDTH) {
        right = MEMO_PAD_WIDTH;
    }

    bottom = y + (ERASER_SIZE / 2);
    if (bottom >= MEMO_PAD_HEIGHT) {
        bottom = MEMO_PAD_HEIGHT;
    }

    for (i = left; i < right; i++) {
        for (j = top; j < bottom; j++) {
            appData->padData.pixels[i][j] = 0;
        }
    }
}

static void UpdatePixelsOnPath(PoketchMemoPad *appData, uint32_t x, uint32_t y, uint32_t endX, uint32_t endY) {
    int majorAxisStep;
    uint32_t minorAxisRounded;
    float minorAxis, minorAxisStep;

    if ((y == endY) && (x == endX)) {
        return;
    }

    float deltaX = (endX > x) ? (float) (endX - x) : (float) (x - endX);
    float deltaY = (endY > y) ? (float) (endY - y) : (float) (y - endY);

    if (deltaX > deltaY) {
        majorAxisStep = (endX > x) ? 1 : -1;

        if (deltaX) {
            minorAxisStep = (float) endY - (float) y;
            minorAxisStep /= deltaX;
        } else {
            minorAxisStep = 0;
        }

        minorAxis = y + minorAxisStep;
        x += majorAxisStep;

        while (x != endX) {
            minorAxisRounded = (uint32_t) minorAxis;

            if ((x < MEMO_PAD_WIDTH) && (minorAxisRounded < MEMO_PAD_HEIGHT)) {
                if ((appData->padData.pencilActive == false) || (appData->padData.pixels[x][minorAxisRounded] != appData->padData.pencilActive)) {
                    if (appData->padData.pencilActive == false) {
                        ErasePixelsAroundPoint(appData, x, minorAxisRounded);
                    }

                    appData->padData.pixels[x][minorAxisRounded] = appData->padData.pencilActive;
                    appData->padData.x = x;
                    appData->padData.y = minorAxisRounded;

                    PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_UPDATE_CONTENT);
                }
            }

            x += majorAxisStep;
            minorAxis += minorAxisStep;
        }
    } else {
        majorAxisStep = (endY > y) ? 1 : -1;

        if (deltaY) {
            minorAxisStep = (float) endX - (float) x;
            minorAxisStep /= deltaY;
        } else {
            minorAxisStep = 0;
        }

        minorAxis = (x) + minorAxisStep;
        y += majorAxisStep;

        while (y != endY) {
            minorAxisRounded = (uint32_t) minorAxis;

            if ((y < MEMO_PAD_HEIGHT) && (minorAxisRounded < MEMO_PAD_WIDTH)) {
                if ((appData->padData.pencilActive == 0) || (appData->padData.pixels[minorAxisRounded][y] != appData->padData.pencilActive)) {
                    if (appData->padData.pencilActive == 0) {
                        ErasePixelsAroundPoint(appData, minorAxisRounded, y);
                    }

                    appData->padData.pixels[minorAxisRounded][y] = appData->padData.pencilActive;
                    appData->padData.x = minorAxisRounded;
                    appData->padData.y = y;

                    PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_UPDATE_CONTENT);
                }
            }

            y += majorAxisStep;
            minorAxis += minorAxisStep;
        }
    }

    if ((endY < MEMO_PAD_HEIGHT) && (endX < MEMO_PAD_WIDTH)) {
        if (appData->padData.pencilActive == false) {
            ErasePixelsAroundPoint(appData, endX, endY);
        }

        appData->padData.x = endX;
        appData->padData.y = endY;

        PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_UPDATE_CONTENT);
    }
}

static bool State_UnloadApp(PoketchMemoPad *appData) {
    switch (appData->taskFuncState) {
        case 0:
            PoketchMemoPadGraphics_StartTask(appData->graphics, MEMO_PAD_GRAPHICS_FREE);
            appData->taskFuncState++;
            break;
        case 1:
            if (PoketchMemoPadGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
