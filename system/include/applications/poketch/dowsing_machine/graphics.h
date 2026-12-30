#ifndef POKEPLATINUM_POKETCH_DOWSING_MACHINE_GRAPHICS_H
#define POKEPLATINUM_POKETCH_DOWSING_MACHINE_GRAPHICS_H

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"

#define DOWSING_MACHINE_TASK_SLOTS 8

#define MAX_DOWSING_ITEMS 8

typedef struct DowsingMachineItemPosition {
    uint16_t x;
    uint16_t y;
    uint16_t range;
} DowsingMachineItemPosition;

typedef struct DowsingMachineData {
    uint32_t touchX;
    uint32_t touchY;
    int dowsingResult;
    uint32_t itemCount;
    DowsingMachineItemPosition itemPositions[MAX_DOWSING_ITEMS];
    bool unused;
} DowsingMachineData;

typedef struct DowsingMachingGraphics {
    const DowsingMachineData *dowsingData;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + DOWSING_MACHINE_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *radarSprite;
    PoketchAnimation_AnimatedSpriteData *itemSprites[MAX_DOWSING_ITEMS];
    PoketchAnimation_SpriteData animData;
    bool allowAnimations;
    uint16_t palette[16];
} DowsingMachineGraphics;

enum DowsingMachineGraphicsTask {
    DOWSING_MACHINE_GRAPHICS_INIT = 0,
    DOWSING_MACHINE_GRAPHICS_FREE,
    DOWSING_MACHINE_GRAPHICS_START_PING,
};

bool PoketchDowsingMachineGraphics_New(DowsingMachineGraphics **graphics, const DowsingMachineData *dowsingData, BgConfig *bgConfig);

void PoketchDowsingMachineGraphics_Free(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_StartTask(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

bool PoketchDowsingMachineGraphics_TaskIsNotActive(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

bool PoketchDowsingMachineGraphics_NoActiveTasks(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_StopAllAnimations(DowsingMachineGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_DOWSING_MACHINE_GRAPHICS_H
