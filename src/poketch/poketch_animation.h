#pragma once

#include "nitro/vec_math.h"
#include "nitro/g2d/g2d_CellAnimation.h"
#include "platinum/narc.h"
#include "nitro/g2d/g2d_Data.h"
#include "nitro/g2d/g2d_OAM.h"

typedef struct PoketchAnimation_AnimatedSpriteData {
    const NNSG2dCellDataBank *cell;
    const NNSG2dAnimBankData *anim;
    NNSG2dCellAnimation spriteAnimation;

    struct PoketchAnimation_AnimatedSpriteData *previousAnimatedSprite;
    struct PoketchAnimation_AnimatedSpriteData *nextAnimatedSprite;

    Vec2f position;
    Mtx22 *affineTransformationPtr;
    Mtx22 affineTransformation;

    union {
        struct {
            uint16_t priority;
            uint16_t oamPriority;
        };

        uint32_t combinedPriority;
    };

    uint16_t cParam;
    uint8_t isHidden;
    uint8_t hasAffineTransform;
    uint16_t charNo;
    uint8_t flipH;
    uint8_t flipV;
    uint16_t rotZ;
    uint8_t mosaic;
} PoketchAnimation_AnimatedSpriteData;

typedef struct PoketchAnimation_AnimationManager {
    PoketchAnimation_AnimatedSpriteData **animatedSpritePtrArray;
    PoketchAnimation_AnimatedSpriteData *lastAnimatedSprite;
    PoketchAnimation_AnimatedSpriteData *animatedSpritePool;
    uint16_t numSlots;
    uint16_t nextUnusedSlotIdx;
    GXOamAttr *oam;
} PoketchAnimation_AnimationManager;

typedef struct PoketchAnimation_AnimationData {
    Vec2f translation;
    uint16_t animIdx;
    uint8_t flip;
    uint8_t oamPriority;
    uint8_t priority;
    uint8_t hasAffineTransform;
} PoketchAnimation_AnimationData;

typedef struct PoketchAnimation_SpriteData {
    void *compressedSprite;
    void *compressedAnim;
    NNSG2dCellDataBank *cell;
    NNSG2dAnimBankData *anim;
} PoketchAnimation_SpriteData;

PoketchAnimation_AnimationManager *PoketchAnimation_SetupAnimationManager();

void PoketchAnimation_FreeAnimationManager(PoketchAnimation_AnimationManager *animMan);

void PoketchAnimation_UpdateAnimations(PoketchAnimation_AnimationManager *animMan);

PoketchAnimation_AnimatedSpriteData *PoketchAnimation_SetupNewAnimatedSprite(PoketchAnimation_AnimationManager *animMan,
                                                                             const PoketchAnimation_AnimationData *animData,
                                                                             const PoketchAnimation_SpriteData *spriteData);

void PoketchAnimation_RemoveAnimatedSprite(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite);

void PoketchAnimation_UpdateAnimationIdx(PoketchAnimation_AnimatedSpriteData *animatedSprite, uint32_t animIdx);

bool PoketchAnimation_AnimationInactive(PoketchAnimation_AnimatedSpriteData *animatedSprite);

void PoketchAnimation_TranslateSprite(PoketchAnimation_AnimatedSpriteData *animatedSprite, float x, float y);

void PoketchAnimation_SetSpritePosition(PoketchAnimation_AnimatedSpriteData *animatedSprite, float x, float y);

void PoketchAnimation_GetSpritePosition(const PoketchAnimation_AnimatedSpriteData *animatedSprite, float *x, float *y);

void PoketchAnimation_HideSprite(PoketchAnimation_AnimatedSpriteData *animatedSprite, bool isHidden);

void PoketchAnimation_SetSpritePrority(PoketchAnimation_AnimationManager *animMan, PoketchAnimation_AnimatedSpriteData *animatedSprite, uint32_t priority);

void PoketchAnimation_SetCParam(PoketchAnimation_AnimatedSpriteData *animatedSprite, uint32_t value);

void PoketchAnimation_SetSpriteCharNo(PoketchAnimation_AnimatedSpriteData *animatedSprite, uint32_t value);

void PoketchAnimation_SetMosaic(PoketchAnimation_AnimatedSpriteData *animatedSprite, bool isMosaic);

void PoketchAnimation_SetSpriteRotation(PoketchAnimation_AnimatedSpriteData *animatedSprite, uint16_t rotation);

bool PoketchAnimation_LoadSpriteFromNARC(PoketchAnimation_SpriteData *spriteData, enum NarcID narcID, uint32_t spriteID, uint32_t animID);

void PoketchAnimation_FreeSpriteData(PoketchAnimation_SpriteData *spriteData);
