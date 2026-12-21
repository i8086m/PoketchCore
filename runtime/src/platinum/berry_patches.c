#include "berry_patches.h"

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID) {
    return BERRY_GROWTH_STAGE_NONE;
}


BOOL BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID) {
    return FALSE;
}
