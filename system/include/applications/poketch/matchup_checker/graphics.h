#ifndef POKEPLATINUM_POKETCH_MATCHUP_CHECKER_GRAPHICS_H
#define POKEPLATINUM_POKETCH_MATCHUP_CHECKER_GRAPHICS_H


#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "party.h"

#define MATCHUP_CHECKER_TASK_SLOTS 4

#define NUM_SPRITES           6
#define SPRITE_BUTTON         0
#define SPRITE_HEART_METER    1
#define SPRITE_LUVDISC_LEFT   2
#define SPRITE_LUVDISC_RIGHT  3
#define SPRITE_MON_ICON_LEFT  4
#define SPRITE_MON_ICON_RIGHT 5

typedef struct MatchupCheckerData {
    uint32_t spriteIndices[MAX_PARTY_SIZE];
    uint16_t species[MAX_PARTY_SIZE];
    uint16_t forms[MAX_PARTY_SIZE];
    uint8_t partySize;
    uint8_t compatibility;
    uint8_t leftMonIdx;
    uint8_t rightMonIdx;
} MatchupCheckerData;

typedef struct MatchupCheckerGraphics {
    const MatchupCheckerData *matchupData;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + MATCHUP_CHECKER_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *sprites[NUM_SPRITES];
    PoketchAnimation_SpriteData indicatorSpriteData;
    PoketchAnimation_SpriteData monIconData;
    uint32_t monIconTileOffset;
    bool killIndicatorTask;
    const int *animationCommands;
    uint32_t commandState;
    uint32_t commandIdx;
    float luvdiscOffset;
    float offsetStep;
    float commandEndOffset;
    uint32_t commandTimer;
} MatchupCheckerGraphics;

enum MatchupCheckerGraphicsTask {
    MATCHUP_CHECKER_GRAPHICS_INIT = 0,
    MATCHUP_CHECKER_GRAPHICS_FREE,
    MATCHUP_CHECKER_GRAPHICS_PRESS_BUTTON,
    MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON,
    MATCHUP_CHECKER_GRAPHICS_UPDATE_LEFT,
    MATCHUP_CHECKER_GRAPHICS_UPDATE_RIGHT,
    MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP,
};

bool PoketchMatchupCheckerGraphics_New(MatchupCheckerGraphics **graphics, const MatchupCheckerData *matchupData, BgConfig *bgConfig);

void PoketchMatchupCheckerGraphics_Free(MatchupCheckerGraphics *graphics);

void PoketchMatchupCheckerGraphics_StartTask(MatchupCheckerGraphics *graphics, enum MatchupCheckerGraphicsTask taskID);

bool PoketchMatchupCheckerGraphics_TaskIsNotActive(MatchupCheckerGraphics *graphics, enum MatchupCheckerGraphicsTask taskID);

bool PoketchMatchupCheckerGraphics_NoActiveTasks(MatchupCheckerGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_MATCHUP_CHECKER_GRAPHICS_H
