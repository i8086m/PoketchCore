#ifndef POKEPLATINUM_POKETCH_DAYCARE_CHECKER_GRAPHICS_H
#define POKEPLATINUM_POKETCH_DAYCARE_CHECKER_GRAPHICS_H


#include "platinum/enums/genders.h"

#include "poketch/poketch_animation.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/daycare.h"
#include "platinum/sys_task_manager.h"

#define DAYCARE_CHECKER_TASK_SLOTS 4

#define NUM_DAYCARE_SPRITES 11

typedef struct DaycareStatus {
    uint8_t numMons;
    uint8_t hasEgg;
    uint32_t iconSpriteIndices[NUM_DAYCARE_MONS];
    uint32_t levels[NUM_DAYCARE_MONS];
    enum Gender genders[NUM_DAYCARE_MONS];
    uint16_t species[NUM_DAYCARE_MONS];
    uint16_t forms[NUM_DAYCARE_MONS];
} DaycareStatus;

typedef struct DaycareCheckerGraphics {
    const DaycareStatus *dayCareSummary;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + DAYCARE_CHECKER_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *sprites[NUM_DAYCARE_SPRITES];
    PoketchAnimation_SpriteData symbolAnimData;
    PoketchAnimation_SpriteData monAnimData;
    uint32_t monIconOffset;
    uint32_t mosaicSize;
    uint32_t mosaicProgress;
    bool clearMosaicSize;
    bool updateMosaic;
    SysTask *mosaicTask;
} DaycareCheckerGraphics;

enum DaycareGraphicsTask {
    DAYCARE_CHECKER_GRAPHICS_INIT = 0,
    DAYCARE_CHECKER_GRAPHICS_FREE,
    DAYCARE_CHECKER_GRAPHICS_RELOAD,
};

bool PoketchDaycareCheckerGraphics_New(DaycareCheckerGraphics **dest, const DaycareStatus *daycareStatus, BgConfig *bgConfig);

void PoketchDaycareCheckerGraphics_Free(DaycareCheckerGraphics *graphics);

void PoketchDaycareCheckerGraphics_StartTask(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

bool PoketchDaycareCheckerGraphics_TaskIsNotActive(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

bool PoketchDaycareCheckerGraphics_NoActiveTasks(DaycareCheckerGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_DAYCARE_CHECKER_GRAPHICS_H
