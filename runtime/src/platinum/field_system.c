#include "field/field_system.h"

#include "applications/poketch/poketch_system.h"

struct PoketchSystem *FieldSystem_GetPoketchSystem(void) {
    PoketchSystem *poketchSystem = nullptr;
    return poketchSystem;
}


BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem) {
    return FALSE;
}
