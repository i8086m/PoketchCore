#pragma once


#include "location.h"
#include "pokeradar.h"
#include "applications/poketch/poketch_system.h"


typedef struct FieldSystem_t {
    SaveData *saveData;
    Location *location;
    RadarChain *chain;
    PoketchSystem *poketchSystem;
} FieldSystem;
