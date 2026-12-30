#ifndef POKEPLATINUM_POKETCH_DOT_ARTIST_GRAPHICS_H
#define POKEPLATINUM_POKETCH_DOT_ARTIST_GRAPHICS_H

#include "applications/poketch/poketch_task.h"

#include "bg_window.h"

#define DOT_ARTIST_TASK_SLOTS 8

#define CANVAS_WIDTH  24
#define CANVAS_HEIGHT 20

typedef struct DotArt {
    uint8_t dots[CANVAS_HEIGHT][CANVAS_WIDTH];
} DotArt;

typedef struct DotArtistGraphics {
    const DotArt *dotArt;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + DOT_ARTIST_TASK_SLOTS];
} DotArtistGraphics;

enum DotArtistGraphicsTask {
    DOT_ARTIST_GRAPHICS_INIT = 0,
    DOT_ARTIST_GRAPHICS_UPDATE,
    DOT_ARTIST_GRAPHICS_FREE,
};

bool PoketchDotArtistGraphics_New(DotArtistGraphics **graphics, const DotArt *dotArt, BgConfig *bgConfig);

void PoketchDotArtistGraphics_Free(DotArtistGraphics *graphics);

void PoketchDotArtistGraphics_StartTask(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

bool PoketchDotArtistGraphics_TaskIsNotActive(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

bool PoketchDotArtistGraphics_NoActiveTasks(DotArtistGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_DOT_ARTIST_GRAPHICS_H
