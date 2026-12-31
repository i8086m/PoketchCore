#ifndef POKEPLATINUM_POKETCH_MARKING_MAP_GRAPHICS_H
#define POKEPLATINUM_POKETCH_MARKING_MAP_GRAPHICS_H

#include "platinum/enums/fieldmap.h"
#include "platinum/enums/roaming_slots.h"

#include "poketch/poketch_animation.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/game_data.h"
#include "platinum/sys_task_manager.h"

#define MARKING_MAP_TASK_SLOTS 4

#define NUM_MARKING_MAP_ICONS 6

typedef struct {
    int playerX;
    int playerY;
    bool positionsUpdated;

    struct {
        uint8_t x;
        uint8_t y;
        uint8_t priority;
        uint8_t isMoving;
    } markers[NUM_MARKING_MAP_ICONS];

    int activeMarker;
    bool markerMoving;
    bool showHiddenLocation[HIDDEN_LOCATION_MAX];

    struct {
        bool isActive;
        enum MapFileID mapID;
    } roamerData[ROAMING_SLOT_MAX];
} MarkingMapData;

typedef struct MarkingMapGraphics {
    const MarkingMapData *mapData;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + MARKING_MAP_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *markerSprites[NUM_MARKING_MAP_ICONS];
    PoketchAnimation_AnimatedSpriteData *hiddenLocationSprites[HIDDEN_LOCATION_MAX];
    PoketchAnimation_AnimatedSpriteData *roamerSprites[ROAMING_SLOT_MAX];
    PoketchAnimation_AnimatedSpriteData *playerCursorSprite;
    PoketchAnimation_SpriteData animData;
    SysTask *updateTask;
} MarkingMapGraphics;

enum MarkingMapGraphicsTask {
    MARKING_MAP_GRAPHICS_INIT = 0,
    MARKING_MAP_GRAPHICS_FREE,
};

bool PoketchMarkingMapGraphics_New(MarkingMapGraphics **dest, const MarkingMapData *mapData, BgConfig *bgConfig);

void PoketchMarkingMapGraphics_Free(MarkingMapGraphics *graphics);

void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

bool PoketchMarkingMapGraphics_TaskIsNotActive(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

bool PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_MARKING_MAP_GRAPHICS_H
