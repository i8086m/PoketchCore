#ifndef POKEPLATINUM_POKETCH_UNUSED_4_GRAPHICS_H
#define POKEPLATINUM_POKETCH_UNUSED_4_GRAPHICS_H

#include "platinum/bg_window.h"

typedef struct Unused4Data {
    uint32_t appID;
} Unused4Data;

typedef struct UnusedApp4Graphics {
    const Unused4Data *data;
    BgConfig *bgConfig;
    uint32_t activeTasks[10];
} UnusedApp4Graphics;

bool PoketchUnusedApp4Graphics_New(UnusedApp4Graphics **dest, const Unused4Data *data, BgConfig *bgConfig);

void PoketchUnusedApp4Graphics_Free(UnusedApp4Graphics *graphics);

void PoketchUnusedApp4Graphics_StartTask(UnusedApp4Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp4Graphics_TaskIsNotActive(UnusedApp4Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp4Graphics_NoActiveTasks(UnusedApp4Graphics *graphics);

#endif // POKEPLATINUM_POKETCH_UNUSED_4_GRAPHICS_H
