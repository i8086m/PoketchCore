#pragma once


#include "platinum/location.h"
#include "poketch/poketch_system.h"


typedef struct FieldSystem_t {
    BgConfig *bgConfig;
    Location *location;
    PoketchSystem *poketchSystem;
} FieldSystem;
