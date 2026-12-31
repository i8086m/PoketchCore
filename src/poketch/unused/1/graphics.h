#ifndef POKEPLATINUM_POKETCH_UNUSED_1_GRAPHICS_H
#define POKEPLATINUM_POKETCH_UNUSED_1_GRAPHICS_H

#include "platinum/bg_window.h"

typedef struct Unused1Data {
    uint32_t unused;
} Unused1Data;

typedef struct UnusedApp1Graphics {
    const Unused1Data *data;
    BgConfig *bgConfig;
    uint32_t activeTasks[10];
} UnusedApp1Graphics;

bool PoketchUnusedApp1Graphics_New(UnusedApp1Graphics **dest, const Unused1Data *data, BgConfig *bgConfig);

void PoketchUnusedApp1Graphics_Free(UnusedApp1Graphics *graphics);

void PoketchUnusedApp1Graphics_StartTask(UnusedApp1Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp1Graphics_TaskIsNotActive(UnusedApp1Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp1Graphics_NoActiveTasks(UnusedApp1Graphics *graphics);

#endif // POKEPLATINUM_POKETCH_UNUSED_1_GRAPHICS_H
