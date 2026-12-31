#pragma once

#include "poketch/poketch_system.h"


FieldSystem *InitFieldSystem();

PoketchSystem *FieldSystem_GetPoketchSystem();

bool FieldSystem_IsRunningTask(FieldSystem *fieldSystem);
