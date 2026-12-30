#pragma once



enum BerryGrowthStage {
    BERRY_GROWTH_STAGE_NONE = 0,
    BERRY_GROWTH_STAGE_PLANTED = 1,
    BERRY_GROWTH_STAGE_SPROUTED = 2,
    BERRY_GROWTH_STAGE_GROWING = 3,
    BERRY_GROWTH_STAGE_BLOOMING = 4,
    BERRY_GROWTH_STAGE_FRUIT = 5,
};

typedef struct BerryPatch {
    uint8_t berryID;
    uint8_t growthStage;
    uint16_t stageMinutesRemaining;
    uint16_t moistureMinutesRemaining;
    uint8_t replantCount;
    uint16_t yield;
    uint8_t moistureRating;
    uint8_t yieldRating;
    uint8_t mulchType;
    uint8_t isGrowing;
} BerryPatch;

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID);

BOOL BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID);
