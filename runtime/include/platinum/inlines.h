#pragma once
#include "field/field_system.h"

static void PoketchMap_GetPlayerLocation(FieldSystem *fieldSystem, int *x, int *z) {
    *x = fieldSystem->location->x;
    *z = fieldSystem->location->z;

    *x /= 32;
    *z /= 32;
}
