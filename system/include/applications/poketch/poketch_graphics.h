#ifndef POKEPLATINUM_POKETCH_GRAPHICS_H
#define POKEPLATINUM_POKETCH_GRAPHICS_H

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"

#define POKETCH_WIDTH_TILES  32
#define POKETCH_HEIGHT_TILES 24

#define POKETCH_SCREEN_TILE_OFFSET_X 2
#define POKETCH_SCREEN_TILE_OFFSET_Y 2

#define POKETCH_DIGITS_NCGR_NUM_TILES 80

enum PoketchGraphicsTask {
    TASK_SETUP_BACKGROUND = 0,
    TASK_REVEAL_SCREEN_1,
    TASK_REVEAL_SCREEN_2,
    TASK_UNUSED_1,
    TASK_CONCEAL_SCREEN,
    TASK_UNUSED_2,
    TASK_UP_HALF_PRESSED,
    TASK_UP_RELEASED,
    TASK_UP_PRESSED,
    TASK_DOWN_HALF_PRESSED,
    TASK_DOWN_RELEASED,
    TASK_DOWN_PRESSED,
    TASK_LOAD_APP_COUNTER,
    TASK_UPDATE_APP_COUNTER,
    TASK_UNLOAD_APP_COUNTER,
    TASK_UNUSED_3,
    TASK_UNUSED_4,
    TASK_FREE_TILEMAP,
};

bool PoketchGraphics_Main(PoketchGraphics_TaskData **taskDataPtr, const PoketchGraphics_ConstTaskData *constTaskData, NNSG2dOamManagerInstance *oamMan,
                          PoketchSystem *poketchSys);

PoketchAnimation_AnimationManager *PoketchGraphics_GetAnimationManager(void);

BgConfig *PoketchGraphics_GetBgConfig(void);

void PoketchGraphics_LoadActivePalette(uint32_t bgOffset, uint32_t objOffset);

void PoketchGraphics_LoadActiveBacklightPalette(uint32_t, uint32_t);

void PoketchGraphics_CopyActivePalette(uint16_t *dest);

void PoketchGraphics_Close(PoketchGraphics_TaskData *taskData);

void PoketchGraphics_StartTask(PoketchGraphics_TaskData *taskData, uint32_t taskId);

bool PoketchGraphics_TaskIsNotActive(PoketchGraphics_TaskData *taskData, uint32_t taskId);

bool PoketchGraphics_NoActiveTasks(PoketchGraphics_TaskData *taskData);

#endif // POKEPLATINUM_POKETCH_GRAPHICS_H
