#include "field/field_system.h"
#include "field_system.h"

#include <stdio.h>
#include <string.h>

#include "heap.h"
#include "applications/poketch/poketch_system.h"


static FieldSystem *sFieldSystem;


FieldSystem *InitFieldSystem() {
    BgConfig *bgConfig = BgConfig_New();

    Location *location = Heap_Alloc(sizeof(Location));
    location->x = 0;
    location->z = 0;

    FieldSystem *fieldSystem = Heap_Alloc(sizeof(FieldSystem));

    memset(fieldSystem, 0, sizeof(FieldSystem));

    fieldSystem->location = location;
    fieldSystem->bgConfig = bgConfig;

    sFieldSystem = fieldSystem;

    return fieldSystem;
}


PoketchSystem *FieldSystem_GetPoketchSystem() {
    return sFieldSystem->poketchSystem;
}

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem) {
    return FALSE; // We don't do field tasks here
}
