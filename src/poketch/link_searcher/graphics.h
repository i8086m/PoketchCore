#ifndef POKEPLATINUM_POKETCH_LINK_SEARCHER_GRAPHICS_H
#define POKEPLATINUM_POKETCH_LINK_SEARCHER_GRAPHICS_H

#include "poketch/poketch_animation.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/message.h"
#include "platinum/string_gf.h"

#define LINK_SEARCHER_TASK_SLOTS 4

#define NUM_SPRITES 4

typedef struct LinkResults {
    int results[4];
} LinkResults;

typedef struct LinkSearcherGraphics {
    const LinkResults *linkResults;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + LINK_SEARCHER_TASK_SLOTS];
    Window window;
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *sprites[NUM_SPRITES];
    PoketchAnimation_SpriteData spriteData;
    MessageLoader *msgLoader;
    String *string;
} LinkSearcherGraphics;

enum LinkSearcherGraphicsTask {
    LINK_SEARCHER_GRAPHICS_INIT = 0,
    LINK_SEARCHER_GRAPHICS_FREE,
    LINK_SEARCHER_GRAPHICS_INTRO,
    LINK_SEARCHER_GRAPHICS_SEARCHING,
    LINK_SEARCHER_GRAPHICS_UNUSABLE,
    LINK_SEARCHER_GRAPHICS_DONT_MOVE,
    LINK_SEARCHER_GRAPHICS_RESULTS,
    LINK_SEARCHER_GRAPHICS_UNUSED,
};

bool PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig);

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

bool PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

bool PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_LINK_SEARCHER_GRAPHICS_H
