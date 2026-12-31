
#pragma once
#include "platinum/berry_patches.h"
#include "platinum/enums/fieldmap.h"
#include "platinum/field/field_system.h"

typedef struct HiddenItemTilePosition {
    uint16_t screenTileX;
    uint16_t screenTileZ;
    uint8_t range;
} HiddenItemTilePosition;

enum HiddenLocation {
    HIDDEN_LOCATION_FULLMOON_ISLAND = 0,
    HIDDEN_LOCATION_NEWMOON_ISLAND = 1,
    HIDDEN_LOCATION_SPRING_PATH = 2,
    HIDDEN_LOCATION_SEABREAK_PATH = 3,
    HIDDEN_LOCATION_MAX = 4,
};

bool SystemVars_CheckHiddenLocation(enum HiddenLocation hiddenLocation);

void PoketchMap_GetPlayerLocation(FieldSystem *fieldSystem, int *x, int *z);

bool MapHeader_IsAtPokemonCenter();

HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem);

BerryPatch *MiscSaveBlock_GetBerryPatches();

uint32_t SpeciesData_GetFormFlipSpriteParam(int monSpecies, int monForm);

bool CommSys_IsInitialized();

void CommManager_InitializePoketchLinkSearch();

void CommManager_EndPoketchLinkSearch();

bool CommManager_IsPoketchSearching();
