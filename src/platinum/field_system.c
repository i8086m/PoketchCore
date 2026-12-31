#include "platinum/field/field_system.h"
#include "platinum/field_system.h"


#include <string.h>

#include "platinum/heap.h"
#include "poketch/poketch_system.h"


static FieldSystem *sFieldSystem;


FieldSystem *InitFieldSystem() {
    BgConfig *bgConfig = BgConfig_New();

    FieldSystem *fieldSystem = Heap_Alloc(sizeof(FieldSystem));

    memset(fieldSystem, 0, sizeof(FieldSystem));

    fieldSystem->bgConfig = bgConfig;

    sFieldSystem = fieldSystem;

    return fieldSystem;
}


PoketchSystem *FieldSystem_GetPoketchSystem() {
    return sFieldSystem->poketchSystem;
}

bool FieldSystem_IsRunningTask(FieldSystem *fieldSystem) {
    return false; // We don't do field tasks here
}
