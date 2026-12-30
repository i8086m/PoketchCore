#ifndef POKEPLATINUM_POKETCH_ROULETTE_GRAPHICS_H
#define POKEPLATINUM_POKETCH_ROULETTE_GRAPHICS_H

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"

#define ROULETTE_TASK_SLOTS 4

#define NUM_SPRITES 4

#define DRAWING_REGION_WIDTH  156
#define DRAWING_REGION_HEIGHT 150

typedef struct RouletteData {
    uint32_t x;
    uint32_t y;
    uint32_t appID;
    uint8_t pixels[DRAWING_REGION_WIDTH][DRAWING_REGION_HEIGHT];
    uint8_t playButtonPressed;
    uint8_t stopButtonPressed;
    uint8_t clearButtonPressed;
} RouletteData;

typedef struct RouletteGraphics {
    const RouletteData *rouletteData;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + ROULETTE_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *sprites[NUM_SPRITES];
    PoketchAnimation_SpriteData animData;
    Window window;
    uint32_t windowBaseTile;
    bool killSpinnerTask;
    bool stopSpinner;
    bool spinnerUpToSpeed;
    uint16_t spinnerAngle;
    uint16_t rotationSpeed;
    uint32_t stopDelay;
} RouletteGraphics;

enum RouletteGraphicsTask {
    ROULETTE_GRAPHICS_INIT = 0,
    ROULETTE_GRAPHICS_FREE,
    ROULETTE_GRAPHICS_UNUSED,
    ROULETTE_GRAPHICS_UPDATE_DRAWING,
    ROULETTE_GRAPHICS_UNUSED2,
    ROULETTE_GRAPHICS_UPDATE_BUTTONS,
    ROULETTE_GRAPHICS_CLEAR_DRAWING,
    ROULETTE_GRAPHICS_RUN_SPINNER,
    ROULETTE_GRAPHICS_STOP_SPINNER,
};

bool PoketchRouletteGraphics_New(RouletteGraphics **dest, const RouletteData *rouletteData, BgConfig *bgConfig);

void PoketchRouletteGraphics_Free(RouletteGraphics *graphics);

void PoketchRouletteGraphics_StartTask(RouletteGraphics *graphics, enum RouletteGraphicsTask taskID);

bool PoketchRouletteGraphics_TaskIsNotActive(RouletteGraphics *graphics, enum RouletteGraphicsTask taskID);

bool PoketchRouletteGraphics_NoActiveTasks(RouletteGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_ROULETTE_GRAPHICS_H
