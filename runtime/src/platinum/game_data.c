
#include "game_data.h"


BOOL SystemVars_CheckHiddenLocation(enum HiddenLocation hiddenLocation) {
    return FALSE;
}

void PoketchMap_GetPlayerLocation(FieldSystem *fieldSystem, int *x, int *z) {
    *x = fieldSystem->location->x;
    *z = fieldSystem->location->z;

    *x /= 32;
    *z /= 32;
}

BOOL MapHeader_IsAtPokemonCenter() {
    return TRUE;
}

HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem) {
    HiddenItemTilePosition *hiddenItems = nullptr;

    return hiddenItems;
}

BerryPatch *MiscSaveBlock_GetBerryPatches() {
    BerryPatch *berryPatch = nullptr;
    return berryPatch;
}

uint32_t SpeciesData_GetFormFlipSpriteParam(int monSpecies, int monForm) {
    return 0; // TBD
}

BOOL CommSys_IsInitialized() {
    return FALSE; // TBD
}

void CommManager_InitializePoketchLinkSearch() {
    // Nothing here
}

void CommManager_EndPoketchLinkSearch() {
    // Nothing here
}

BOOL CommManager_IsPoketchSearching() {
    return FALSE;
}
