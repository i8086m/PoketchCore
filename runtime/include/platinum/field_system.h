#ifndef POKEPLATINUM_FIELD_SYSTEM_H
#define POKEPLATINUM_FIELD_SYSTEM_H

#include "applications/poketch/poketch_system.h"

PoketchSystem *FieldSystem_GetPoketchSystem(void);

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem);

#endif // POKEPLATINUM_FIELD_SYSTEM_H
