

#include <stdlib.h>
#include <stdio.h>

#include "applications/poketch/poketch_system.h"
#include "field_system.h"
#include "nitro/types.h"
#include "applications/poketch/digital_watch/graphics.h"
#include "applications/poketch/poketch_system.h"


#include "../../../system/src/applications/poketch/digital_watch/main.c"

#include "field/field_system.h"
#include "pokeradar.h"
#include "system.h"


// To prevent segfault on unported graphics calls
u8 gFakeIoRegs[0x2000] = {0};


FieldSystem *FieldSystem_New_Custom(enum HeapID heapID) {
    FieldSystem *fs = Heap_Alloc(heapID, sizeof(FieldSystem));
    memset(fs, 0, sizeof(FieldSystem));

    static Location loc = {
        .mapHeaderID = MAP_HEADER_EVERYWHERE,
        .warpId = 0,
        .x = 0,
        .z = 0,
        .faceDirection = 0,
    };

    // Not used anywhere for real
    fs->saveData = nullptr;
    fs->location = &loc;
    fs->chain = RadarChain_New_Custom(heapID);

    return fs;
}





NNSG2dOamManagerInstance *NNSG2dOamManagerInstance_New_Custom(enum HeapID heapID) {
    NNSG2dOamManagerInstance *oam = Heap_Alloc(heapID, sizeof(FieldSystem));
    memset(oam, 0, sizeof(FieldSystem));

    oam->GUID = 0;

    return oam;
}



int main() {

    SaveData *saveData = nullptr;

    constexpr enum HeapID heap_id = 0;

    InitSystem();

    BgConfig *bgc = BgConfig_New(heap_id);

    FieldSystem *fs = FieldSystem_New_Custom(heap_id);
    NNSG2dOamManagerInstance *nman = NNSG2dOamManagerInstance_New_Custom(heap_id);

    PoketchSystem *ps;
    PoketchDigitalWatch *app;

    printf("Start!\n");
    PoketchSystem_Create(fs, &ps, saveData, bgc, nman);
    fs->poketchSystem = ps;
    FieldSystem_SetFieldSystem(fs);

    printf("Finish setting up context\n");

    NitroStaticInit();
    printf("Static init ok\n");

    ps->currAppInit((void*)&app, ps, bgc, 0);
    printf("App init ok\n");


    SysTask *task = nullptr;

    while (true) { // we ballin'
        Task_Main(task, app);
    }

    // Stopping
    ps->currAppShutdown((void*)nullptr);

    return EXIT_SUCCESS;
}
