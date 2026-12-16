#pragma once

#include "applications/poketch/poketch_system.h"


FieldSystem *InitFieldSystem();

PoketchSystem *FieldSystem_GetPoketchSystem();

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem);
