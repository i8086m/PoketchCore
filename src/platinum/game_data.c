#include "platinum/game_data.h"

#include "enums/genders.h"
#include "poketch/poketch_map.h"


typedef struct SpawnLocation {
    uint16_t flyMapHeaderID;
    uint16_t flyX;
    uint16_t flyZ;
} SpawnLocation;

typedef enum MapHeaderID {
    MAP_HEADER_TWINLEAF_TOWN,
    MAP_HEADER_SANDGEM_TOWN,
    MAP_HEADER_FLOAROMA_TOWN,
    MAP_HEADER_SOLACEON_TOWN,
    MAP_HEADER_CELESTIC_TOWN,
    MAP_HEADER_JUBILIFE_CITY,
    MAP_HEADER_CANALAVE_CITY,
    MAP_HEADER_OREBURGH_CITY,
    MAP_HEADER_ETERNA_CITY,
    MAP_HEADER_HEARTHOME_CITY,
    MAP_HEADER_PASTORIA_CITY,
    MAP_HEADER_VEILSTONE_CITY,
    MAP_HEADER_SUNYSHORE_CITY,
    MAP_HEADER_SNOWPOINT_CITY,
    MAP_HEADER_POKEMON_LEAGUE,
    MAP_HEADER_FIGHT_AREA,
    MAP_HEADER_SURVIVAL_AREA,
    MAP_HEADER_RESORT_AREA,
    MAP_HEADER_ROUTE_221,
} MapHeaderID;

static const SpawnLocation sSpawnLocations[] = {
    {.flyMapHeaderID = MAP_HEADER_TWINLEAF_TOWN, .flyX = 0x74, .flyZ = 0x376},
    {.flyMapHeaderID = MAP_HEADER_SANDGEM_TOWN, .flyX = 0xB1, .flyZ = 0x34B},
    {.flyMapHeaderID = MAP_HEADER_FLOAROMA_TOWN, .flyX = 0xB0, .flyZ = 0x29B},
    {.flyMapHeaderID = MAP_HEADER_SOLACEON_TOWN, .flyX = 0x236, .flyZ = 0x291},
    {.flyMapHeaderID = MAP_HEADER_CELESTIC_TOWN, .flyX = 0x1D8, .flyZ = 0x21B},
    {.flyMapHeaderID = MAP_HEADER_JUBILIFE_CITY, .flyX = 0xB4, .flyZ = 0x309},
    {.flyMapHeaderID = MAP_HEADER_CANALAVE_CITY, .flyX = 0x3A, .flyZ = 0x2D3},
    {.flyMapHeaderID = MAP_HEADER_OREBURGH_CITY, .flyX = 0x12F, .flyZ = 0x2F5},
    {.flyMapHeaderID = MAP_HEADER_ETERNA_CITY, .flyX = 0x131, .flyZ = 0x213},
    {.flyMapHeaderID = MAP_HEADER_HEARTHOME_CITY, .flyX = 0x1D1, .flyZ = 0x2BA},
    {.flyMapHeaderID = MAP_HEADER_PASTORIA_CITY, .flyX = 0x258, .flyZ = 0x330},
    {.flyMapHeaderID = MAP_HEADER_VEILSTONE_CITY, .flyX = 0x2CD, .flyZ = 0x264},
    {.flyMapHeaderID = MAP_HEADER_SUNYSHORE_CITY, .flyX = 0x35C, .flyZ = 0x311},
    {.flyMapHeaderID = MAP_HEADER_SNOWPOINT_CITY, .flyX = 0x17B, .flyZ = 0xEA},
    {.flyMapHeaderID = MAP_HEADER_POKEMON_LEAGUE, .flyX = 0x34A, .flyZ = 0x257},
    {.flyMapHeaderID = MAP_HEADER_FIGHT_AREA, .flyX = 0x287, .flyZ = 0x1AE},
    {.flyMapHeaderID = MAP_HEADER_SURVIVAL_AREA, .flyX = 0x293, .flyZ = 0x153},
    {.flyMapHeaderID = MAP_HEADER_RESORT_AREA, .flyX = 0x322, .flyZ = 0x1D9},
    {.flyMapHeaderID = MAP_HEADER_ROUTE_221, .flyX = 0x132, .flyZ = 0x38E},
};

bool SystemVars_CheckHiddenLocation(enum HiddenLocation hiddenLocation) {
    return false; // Don't display hidden locations on the map
}

void PoketchMap_GetPlayerLocation(int *x, int *z) {
    const MapHeaderID currentLocation = MAP_HEADER_HEARTHOME_CITY;
    for (int i = 0; i < NELEMS(sSpawnLocations); i++) {
        if (sSpawnLocations[i].flyMapHeaderID == currentLocation) {
            *x = sSpawnLocations[i].flyX / 32;
            *z = sSpawnLocations[i].flyZ / 32;
            return;
        }
    }
    *x = sSpawnLocations[0].flyX / 32;
    *z = sSpawnLocations[0].flyZ / 32;
}

HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems() {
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

static bool sCommManagerIsSearching = false;

bool CommSys_IsInitialized() {
    return sCommManagerIsSearching;
}

void CommManager_InitializePoketchLinkSearch() {
    sCommManagerIsSearching = true;
}

void CommManager_EndPoketchLinkSearch() {
    sCommManagerIsSearching = false;
}

bool CommManager_IsPoketchSearching() {
    return sCommManagerIsSearching;
}

int CommManager_GetLinkCount(int linkID) {
    // Set each category's total here.
    // Each is assigned to one representative ID
    // because Link Searcher sums IDs per category.

    switch (linkID) {
        case 9: // Union Room
            return 0;
        case 10: // Underground
            return 0;
        case 1: // Colosseum
            return 0;
        case 0: // Other Links
            return 1;
        default:
            return 0;
    }
}

uint32_t TrainerInfo_Gender() {
    return GENDER_FEMALE;
}
