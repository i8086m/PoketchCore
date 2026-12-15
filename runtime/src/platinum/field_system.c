#include "field/field_system.h"
#include "field_system.h"

#include "applications/poketch/poketch_system.h"


static FieldSystem *sFieldSystem;

void FieldSystem_SetFieldSystem(FieldSystem *fs) {
    sFieldSystem = fs;
}

PoketchSystem *FieldSystem_GetPoketchSystem() {
    return sFieldSystem->poketchSystem;
}

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem) {
    return FALSE;
}
