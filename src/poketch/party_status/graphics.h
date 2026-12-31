#ifndef POKEPLATINUM_POKETCH_PARTY_STATUS_GRAPHICS_H
#define POKEPLATINUM_POKETCH_PARTY_STATUS_GRAPHICS_H


#include "poketch/poketch_animation.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/party.h"
#include "platinum/sys_task_manager.h"

#define PARTY_STATUS_TASK_SLOTS 8

typedef struct PartyStatus {
    int partyCount;

    struct {
        uint32_t iconSpriteIndex;
        uint16_t species;
        uint16_t currentHp;
        uint16_t maxHp;
        uint16_t hasItem;
        uint16_t hasStatus;
        uint8_t isEgg;
        uint8_t form;
    } mons[MAX_PARTY_SIZE];

    uint16_t screenTouched;
    uint16_t screenTapped;
    uint32_t touchX;
    uint32_t touchY;
} PartyStatus;

typedef struct PartyStatusGraphics PartyStatusGraphics;

typedef struct MonIconBounceAnim {
    PartyStatusGraphics *graphics;
    const PartyStatus *partyData;
    uint8_t taskState;
    uint8_t timer;
    uint8_t monSlot;
    uint8_t numCompleted;
    uint8_t bounceWait;
    uint8_t minBounces;
    int spriteOffset;
} MonIconBounceAnim;

struct PartyStatusGraphics {
    const PartyStatus *partyData;
    BgConfig *bgConfig;
    PoketchAnimation_AnimationManager *animMan;
    uint32_t activeTaskIds[POKETCH_TASK_SLOT_BASE + PARTY_STATUS_TASK_SLOTS];
    uint32_t hpBarBaseTile;
    uint32_t partyCount;
    Window hpBarWindows[MAX_PARTY_SIZE];
    PoketchAnimation_AnimatedSpriteData *monSprites[MAX_PARTY_SIZE];
    PoketchAnimation_AnimatedSpriteData *itemSprites[MAX_PARTY_SIZE];
    PoketchAnimation_SpriteData monAnimData;
    PoketchAnimation_SpriteData itemSpriteData;
    SysTask *bounceTask;
    MonIconBounceAnim bounceData;
    uint8_t iconSpriteBuffer[640];
};

enum PartyStatusTask {
    PARTY_STATUS_GRAPHICS_INIT = 0,
    PARTY_STATUS_GRAPHICS_FREE,
    PARTY_STATUS_GRAPHICS_REFRESH,
};

#include "platinum/bg_window.h"

bool PartyStatusGraphics_New(PartyStatusGraphics **dest, const PartyStatus *playerParty, BgConfig *bgConfig);

void PartyStatusGraphics_Free(PartyStatusGraphics *graphics);

void PartyStatusGraphics_StartTask(PartyStatusGraphics *graphics, enum PartyStatusTask taskId);

bool PartyStatusGraphics_TaskIsNotActive(PartyStatusGraphics *graphics, enum PartyStatusTask taskId);

bool PartyStatusGraphics_NoActiveTasks(PartyStatusGraphics *graphics);

uint32_t PoketchPartyStatusGraphics_CheckTouchingMon(uint32_t touchX, uint32_t touchY, uint32_t partyCount);

#endif // POKEPLATINUM_POKETCH_PARTY_STATUS_GRAPHICS_H
