#pragma once


#include "location.h"
#include "applications/poketch/poketch_system.h"


typedef struct FieldSystem_t {
    BgConfig *bgConfig;
    Location *location;
    PoketchSystem *poketchSystem;
} FieldSystem;
