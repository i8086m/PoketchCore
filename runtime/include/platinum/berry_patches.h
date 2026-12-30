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
    u8 berryID;
    u8 growthStage;
    u16 stageMinutesRemaining;
    u16 moistureMinutesRemaining;
    u8 replantCount;
    u16 yield;
    u8 moistureRating;
    u8 yieldRating;
    u8 mulchType;
    u8 isGrowing;
} BerryPatch;

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID);

BOOL BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID);
