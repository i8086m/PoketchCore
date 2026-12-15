#ifndef POKEPLATINUM_SCRIPT_MANAGER_H
#define POKEPLATINUM_SCRIPT_MANAGER_H


#include "field/field_system_decl.h"
#include "overlay005/save_info_window.h"

typedef struct HiddenItemTilePosition {
    u16 screenTileX;
    u16 screenTileZ;
    u8 range;
} HiddenItemTilePosition;


HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem, enum HeapID heapID);

#endif // POKEPLATINUM_SCRIPT_MANAGER_H
