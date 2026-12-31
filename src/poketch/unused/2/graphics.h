#ifndef POKEPLATINUM_POKETCH_UNUSED_2_GRAPHICS_H
#define POKEPLATINUM_POKETCH_UNUSED_2_GRAPHICS_H

#include "platinum/bg_window.h"

#define NUM_BUTTONS 6

typedef struct Unused2Data {
    uint32_t unused;
    bool buttonUnlocked[NUM_BUTTONS];
    uint16_t pressedButtonID;
} Unused2Data;

typedef struct UnusedApp2Graphics {
    const Unused2Data *appData;
    BgConfig *bgConfig;
    uint32_t activeTasks[6];
} UnusedApp2Graphics;

bool PoketchUnusedApp2Graphics_New(UnusedApp2Graphics **dest, const Unused2Data *data, BgConfig *bgConfig);

void PoketchUnusedApp2Graphics_Free(UnusedApp2Graphics *graphics);

void PoketchUnusedApp2Graphics_StartTask(UnusedApp2Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp2Graphics_TaskIsNotActive(UnusedApp2Graphics *graphics, uint32_t taskID);

bool PoketchUnusedApp2Graphics_NoActiveTasks(UnusedApp2Graphics *graphics);

#endif // POKEPLATINUM_POKETCH_UNUSED_2_GRAPHICS_H
