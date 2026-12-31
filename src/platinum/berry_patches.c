#include "platinum/berry_patches.h"

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID) {
    return BERRY_GROWTH_STAGE_NONE;
}


bool BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID) {
    return false;
}
