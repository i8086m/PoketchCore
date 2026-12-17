#include "field/field_system.h"
#include "field_system.h"

#include <stdio.h>
#include <string.h>

#include "heap.h"
#include "applications/poketch/poketch_system.h"


static FieldSystem *sFieldSystem;


FieldSystem *InitFieldSystem() {
    BgConfig *bgConfig = BgConfig_New(HEAP_ID_APPLICATION);

    Location *location = Heap_Alloc(HEAP_ID_APPLICATION, sizeof(Location));
    location->mapHeaderID = 0;
    location->x = 0;
    location->z = 0;

    RadarChain *chain = Heap_Alloc(HEAP_ID_APPLICATION, sizeof(RadarChain));
    chain->dummy = 0xDEADBEEF; // Dummy value, this struct is reduntant

    FieldSystem *fieldSystem = Heap_Alloc(HEAP_ID_APPLICATION, sizeof(FieldSystem));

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
