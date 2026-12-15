#pragma once

#include "overlay_manager.h"
#include "applications/poketch/poketch_system.h"

void FieldSystem_SetFieldSystem(FieldSystem *fs);

PoketchSystem *FieldSystem_GetPoketchSystem();

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem);
