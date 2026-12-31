
#include "platinum/game_data.h"


bool SystemVars_CheckHiddenLocation(enum HiddenLocation hiddenLocation) {
    return false;
}

void PoketchMap_GetPlayerLocation(FieldSystem *fieldSystem, int *x, int *z) {
    *x = fieldSystem->location->x;
    *z = fieldSystem->location->z;

    *x /= 32;
    *z /= 32;
}

bool MapHeader_IsAtPokemonCenter() {
    return true;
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

bool CommSys_IsInitialized() {
    return false; // TBD
}

void CommManager_InitializePoketchLinkSearch() {
    // Nothing here
}

void CommManager_EndPoketchLinkSearch() {
    // Nothing here
}

bool CommManager_IsPoketchSearching() {
    return false;
}
