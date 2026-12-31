#include "nitro/nitro.h"

#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"
#include "poketch/roulette/graphics.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define ROULETTE_BUTTON_START 0
#define ROULETTE_BUTTON_STOP  1
#define ROULETTE_BUTTON_CLEAR 2

typedef struct Poketch_Roulette {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    uint8_t currentlyDrawing;
    RouletteData rouletteData;
    RouletteGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    uint32_t button;
} PoketchRoulette;

typedef bool (*StateFunc)(PoketchRoulette *);

enum RouletteState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void Roulette_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchRoulette *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchRoulette *appData, enum RouletteState newState);

static bool State_LoadApp(PoketchRoulette *appData);

static bool State_UpdateApp(PoketchRoulette *appData);

static bool State_UnloadApp(PoketchRoulette *appData);

static bool GetTouchStartPosition(PoketchRoulette *appData);

static bool GetTouchContinuePosition(PoketchRoulette *appData);

static void UpdatePixelsOnPath(PoketchRoulette *appData, uint32_t x, uint32_t y, uint32_t endX, uint32_t endY);

static void ClearPixelArray(RouletteData *rouletteData);

void Roulette_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchRoulette *roulette = Heap_Alloc(sizeof(PoketchRoulette));

    if (roulette != nullptr) {
        if (Init(roulette, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, roulette, 1) != nullptr) {
                *appData = roulette;
                return true;
            }
        }

        Heap_Free(roulette);
    }

    return false;
}

static bool Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sButtonHitboxes[] = {
        {.rect = {.top = 34, .bottom = 66, .left = 167, .right = 207}},
        {.rect = {.top = 80, .bottom = 112, .left = 167, .right = 207}},
        {.rect = {.top = 126, .bottom = 158, .left = 167, .right = 207}}
    };

    appData->rouletteData.appID = appID;
    appData->rouletteData.playButtonPressed = false;
    appData->rouletteData.stopButtonPressed = true;
    appData->rouletteData.clearButtonPressed = false;

    if (PoketchRouletteGraphics_New(&appData->graphics, &appData->rouletteData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->currentlyDrawing = false;

        ClearPixelArray(&appData->rouletteData);

        appData->buttonManager = PoketchButtonManager_New(sButtonHitboxes, NELEMS(sButtonHitboxes), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchRoulette *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchRouletteGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchRoulette *roulette = appData;

    if (roulette->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(roulette->poketchSys, roulette->buttonManager);

        if (stateFuncs[roulette->state](roulette)) {
            PoketchSystem *ps = roulette->poketchSys;
            Free(roulette);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchRoulette *roulette = appData;

    roulette->buttonState = buttonState;
    roulette->button = buttonID;
}

static void Exit(void *appData) {
    ((PoketchRoulette *) appData)->shouldExit = true;
}

static void ChangeState(PoketchRoulette *appData, enum RouletteState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchRoulette *appData) {
    switch (appData->subState) {
        case 0:
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchRouletteGraphics_TaskIsNotActive(appData->graphics, ROULETTE_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchRoulette *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
    }

    switch (appData->subState) {
        case 0:
            if (PoketechSystem_IsRunningTask(appData->poketchSys)) {
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                switch (appData->button) {
                    case ROULETTE_BUTTON_START:
                        appData->rouletteData.playButtonPressed = true;
                        appData->rouletteData.stopButtonPressed = false;
                        appData->rouletteData.clearButtonPressed = true;
                        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_RUN_SPINNER);
                        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                        appData->subState = 1;
                        break;
                    case ROULETTE_BUTTON_STOP:
                        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                        break;
                    case ROULETTE_BUTTON_CLEAR:
                        appData->rouletteData.clearButtonPressed = true;
                        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                        appData->subState = 3;
                        break;
                }

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                break;
            }

            if (appData->currentlyDrawing) {
                uint32_t prevX = appData->rouletteData.x;
                uint32_t prevY = appData->rouletteData.y;

                if (GetTouchContinuePosition(appData)) {
                    UpdatePixelsOnPath(appData, prevX, prevY, appData->rouletteData.x, appData->rouletteData.y);
                } else {
                    appData->currentlyDrawing = false;
                }
            } else if (GetTouchStartPosition(appData)) {
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
                appData->currentlyDrawing = true;
            }
            break;
        case 1:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                switch (appData->button) {
                    case ROULETTE_BUTTON_CLEAR:
                    case ROULETTE_BUTTON_START:
                        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                        break;
                    case ROULETTE_BUTTON_STOP:
                        appData->rouletteData.playButtonPressed = true;
                        appData->rouletteData.stopButtonPressed = true;
                        appData->rouletteData.clearButtonPressed = true;
                        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_STOP_SPINNER);
                        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                        appData->subState = 2;
                        break;
                }

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                break;
            }
            break;
        case 2:
            if (PoketchRouletteGraphics_TaskIsNotActive(appData->graphics, ROULETTE_GRAPHICS_STOP_SPINNER)) {
                appData->rouletteData.playButtonPressed = false;
                appData->rouletteData.stopButtonPressed = true;
                appData->rouletteData.clearButtonPressed = false;
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                appData->subState = 0;
            }
            break;
        case 3:
            if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
                appData->rouletteData.clearButtonPressed = false;
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                appData->subState = 0;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
                appData->rouletteData.clearButtonPressed = false;
                ClearPixelArray(&appData->rouletteData);
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_CLEAR_DRAWING);
                appData->subState = 0;
                break;
            }
            break;
    }

    return false;
}

static bool GetTouchStartPosition(PoketchRoulette *appData) {
    uint32_t x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if ((x - POKETCH_SCREEN_MIN_X < DRAWING_REGION_WIDTH - 1) & (y - POKETCH_SCREEN_MIN_Y < DRAWING_REGION_HEIGHT - 1)) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            if (appData->rouletteData.pixels[x][y] == 0) {
                appData->rouletteData.pixels[x][y] = 1;
                appData->rouletteData.x = x;
                appData->rouletteData.y = y;
                return true;
            }
        }
    }
    return false;
}

static bool GetTouchContinuePosition(PoketchRoulette *appData) {
    uint32_t x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if ((x - POKETCH_SCREEN_MIN_X < DRAWING_REGION_WIDTH - 1) & (y - POKETCH_SCREEN_MIN_Y < DRAWING_REGION_HEIGHT - 1)) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            appData->rouletteData.x = x;
            appData->rouletteData.y = y;

            return true;
        }
    }
    return false;
}

static void UpdatePixelsOnPath(PoketchRoulette *appData, uint32_t x, uint32_t y, uint32_t endX, uint32_t endY) {
    float minorAxisStep;

    if ((y == endY) && (x == endX)) {
        return;
    }

    uint32_t deltaX = endX > x ? endX - x : x - endX;
    uint32_t deltaY = endY > y ? endY - y : y - endY;

    if (deltaX > deltaY) {
        uint32_t xStep = endX > x ? 1 : -1;

        if (deltaX) {
            minorAxisStep = (float) (endY - y) * 1.0f;
            minorAxisStep /= (float) deltaX;
        } else {
            minorAxisStep = 0;
        }

        float minorAxis = (float) y + minorAxisStep;
        x += xStep;

        while (x != endX) {
            uint32_t minorAxisRounded = (uint32_t) minorAxis;

            if ((x < DRAWING_REGION_WIDTH) && (minorAxisRounded < DRAWING_REGION_HEIGHT)) {
                if (appData->rouletteData.pixels[x][minorAxisRounded] == 0) {
                    appData->rouletteData.pixels[x][minorAxisRounded] = 0;
                    appData->rouletteData.x = x;
                    appData->rouletteData.y = minorAxisRounded;
                    PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
                }
            }

            x += xStep;
            minorAxis += minorAxisStep;
        }
    } else {
        uint32_t yStep = endY > y ? 1 : -1;

        if (deltaY) {
            minorAxisStep = (float) (endX - x) * 1.0f;
            minorAxisStep /= (float) deltaY;
        } else {
            minorAxisStep = 0;
        }

        float minorAxis = (float) x + minorAxisStep;
        y += yStep;

        while (y != endY) {
            uint32_t minorAxisRounded = (uint32_t) minorAxis;

            if ((y < DRAWING_REGION_HEIGHT) && (minorAxisRounded < DRAWING_REGION_WIDTH)) {
                if (appData->rouletteData.pixels[minorAxisRounded][y] == 0) {
                    appData->rouletteData.pixels[minorAxisRounded][y] = 1;
                    appData->rouletteData.x = minorAxisRounded;
                    appData->rouletteData.y = y;
                    PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
                }
            }

            y += yStep;
            minorAxis += minorAxisStep;
        }
    }

    if ((endY < DRAWING_REGION_HEIGHT) && (endX < DRAWING_REGION_WIDTH)) {
        appData->rouletteData.x = endX;
        appData->rouletteData.y = endY;
        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
    }
}

static bool State_UnloadApp(PoketchRoulette *appData) {
    switch (appData->subState) {
        case 0:
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchRouletteGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static void ClearPixelArray(RouletteData *rouletteData) {
    for (int x = 0; x < DRAWING_REGION_WIDTH; x++) {
        for (int y = 0; y < DRAWING_REGION_HEIGHT; y++) {
            rouletteData->pixels[x][y] = 0;
        }
    }
}
