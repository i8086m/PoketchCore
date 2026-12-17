#include "field/field_system.h"
#include "field_system.h"

#include <stdio.h>
#include <string.h>

#include "heap.h"
#include "applications/poketch/poketch_system.h"


static FieldSystem *sFieldSystem;


FieldSystem *InitFieldSystem() {
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD2, HEAP_SIZE_FIELD2);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD3, HEAP_SIZE_FIELD3);
    Heap_Create(HEAP_ID_SYSTEM, HEAP_ID_NETWORK_ICON, HEAP_SIZE_NETWORK_ICON);

    BgConfig *bgConfig = BgConfig_New(HEAP_ID_FIELD2);

    Location *location = Heap_Alloc(HEAP_ID_FIELD2, sizeof(Location));
    location->mapHeaderID = MAP_HEADER_TWINLEAF_TOWN;
    location->warpId = WARP_ID_NONE;
    location->x = 0;
    location->z = 0;
    location->faceDirection = FACE_DOWN;

    RadarChain *chain = Heap_Alloc(HEAP_ID_FIELD2, sizeof(RadarChain));
    chain->dummy = 0xDEADBEEF; // Dummy value, this struct is reduntant

    FieldSystem *fieldSystem = Heap_Alloc(HEAP_ID_FIELD2, sizeof(FieldSystem));

    memset(fieldSystem, 0, sizeof(FieldSystem));

    fieldSystem->saveData = (SaveData *) 0xDEADBEEF; // Well it just has to exist because system wants it
    fieldSystem->chain = chain; // Ditto
    fieldSystem->location = location;
    fieldSystem->bgConfig = bgConfig; // TODO Might get away with null to, gotta check

    sFieldSystem = fieldSystem;

    return fieldSystem;
}


PoketchSystem *FieldSystem_GetPoketchSystem() {
    return sFieldSystem->poketchSystem;
}

BOOL FieldSystem_IsRunningTask(FieldSystem *fieldSystem) {
    return FALSE; // We don't do field tasks here
}
