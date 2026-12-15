#include "berry_patches.h"

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID)
{
    return patches[patchID].growthStage;
}


BOOL BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID)
{
    return patches[patchID].isGrowing;
}
