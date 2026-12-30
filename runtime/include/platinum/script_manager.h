#pragma once


#include "field/field_system_decl.h"

typedef struct HiddenItemTilePosition {
    u16 screenTileX;
    u16 screenTileZ;
    u8 range;
} HiddenItemTilePosition;


HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem);
