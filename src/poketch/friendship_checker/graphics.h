#ifndef POKEPLATINUM_POKETCH_FRIENDSHIP_CHECKER_GRAPHICS_H
#define POKEPLATINUM_POKETCH_FRIENDSHIP_CHECKER_GRAPHICS_H


#include "poketch/poketch_animation.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/party.h"
#include "platinum/sys_task_manager.h"

#define FRIENDSHIP_CHECKER_TASK_SLOTS 8

#define FRIENDSHIP_LIKE    0
#define FRIENDSHIP_HATE    1
#define FRIENDSHIP_NEUTRAL 2

enum TapState {
    TAP_STATE_IDLE = 0,
    TAP_STATE_FIRST_TAP,
    TAP_STATE_HELD_TOO_LONG,
    TAP_STATE_FIRST_RELEASE,
    TAP_STATE_DOUBLE_TAP,
};

enum FriendshipCheckerGraphicsTask {
    FRIENDSHIP_CHECKER_GRAPHICS_INIT = 0,
    FRIENDSHIP_CHECKER_GRAPHICS_FREE,
};

typedef struct FriendshipCheckerData {
    int monCount;

    struct {
        uint32_t spriteIdx;
        uint16_t species;
        uint16_t unused;
        uint16_t form;
        uint8_t friendship;
        uint8_t intensity;
    } party[MAX_PARTY_SIZE];

    uint16_t screenHeld;
    uint16_t screenTapped;
    uint32_t touchX;
    uint32_t touchY;
} FriendshipCheckerData;

typedef struct PokemonGraphic {
    PoketchAnimation_AnimatedSpriteData *iconSprite;
    PoketchAnimation_AnimatedSpriteData *actionSprite;
    Vec3f velocity;
    Vec3f position;
    Vec3f iconOffset;
    uint8_t action;
    uint8_t unused[2];
    uint8_t collisionCooldown;
    uint8_t flipSprite;
    uint8_t unused2;
    uint8_t bumpedFromRest;

    union {
        uint32_t jumpState;

        struct {
            uint8_t jumpStarted;
            uint8_t jumpProgress;
            uint8_t jumpPhase;
        };
    };
} PokemonGraphic;

typedef struct FriendshipCheckerGraphics {
    const FriendshipCheckerData *friendshipData;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + FRIENDSHIP_CHECKER_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_SpriteData monAnimData;
    PoketchAnimation_SpriteData heartAnimData;
    Vec3f plannedPosition[MAX_PARTY_SIZE];
    Vec3f offsetPosition;
    SysTask *updateTask;
    uint32_t unused[12];
    enum TapState tapState;
    uint32_t tapStateCounter;
    uint32_t touchedMonIdx;
    uint32_t prevTouchedMonIdx;
    uint32_t unused2;
    bool touchingMonIcon;
    bool tappedOnMonIcon;
    uint32_t jumpingMons;
    uint32_t unused3[12];
    PokemonGraphic pokemon[MAX_PARTY_SIZE];
    uint32_t touchX;
    uint32_t touchY;
} FriendshipCheckerGraphics;

bool PoketchFriendshipCheckerGraphics_New(FriendshipCheckerGraphics **dest, const FriendshipCheckerData *appState, BgConfig *bgConfig);

void PoketchFriendshipCheckerGraphics_Free(FriendshipCheckerGraphics *graphics);

void PoketchFriendshipCheckerGraphics_StartTask(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

bool PoketchFriendshipCheckerGraphics_TaskIsNotActive(FriendshipCheckerGraphics *graphics, enum FriendshipCheckerGraphicsTask taskID);

bool PoketchFriendshipCheckerGraphics_NoActiveTasks(FriendshipCheckerGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_FRIENDSHIP_CHECKER_GRAPHICS_H
