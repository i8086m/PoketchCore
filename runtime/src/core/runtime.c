#include "core/runtime.h"

#include <stdlib.h>
#include <stdio.h>

#include "field_system.h"
#include "nitro/types.h"
#include "game_overlay.h"
#include "heap.h"
#include "field/field_system.h"
#include "pokeradar.h"
#include "system.h"
#include "vars_flags.h"
#include "applications/poketch/unavailable/graphics.h"

static uint32_t framebuffer[FB_WIDTH * FB_HEIGHT];


uint32_t *getFramebuffer() {
    return framebuffer;
}

// Please future me find a way to remove this shit
static NNSG2dOamManagerInstance *createOam(enum HeapID heapID) {
    NNSG2dOamManagerInstance *oam = Heap_Alloc(heapID, sizeof(FieldSystem));
    oam->dummy = 0xDEADBEEF;
    return oam;
}


void createPoketch(FieldSystem *fieldSystem) {
    Poketch *poketch = SaveData_GetPoketch(fieldSystem->saveData);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    if (Poketch_IsEnabled(poketch)) {
        //Overlay_LoadByID(FS_OVERLAY_ID(poketch), 2);
        PoketchSystem_Create(fieldSystem, &fieldSystem->poketchSystem, fieldSystem->saveData, fieldSystem->bgConfig, createOam(1));
    } else {
        // The Pokétch is difficult to obtain!?
        Overlay_LoadByID(FS_OVERLAY_ID(poketch_unavailable), 2);
        PoketchUnavailableScreen_Init(fieldSystem->bgConfig);
    }
}

constexpr enum HeapID heap_id = 0;

static void RuntimeRender() {
    // Clear the frame
    for (int i = 0; i < FB_WIDTH * FB_HEIGHT; ++i) {
        framebuffer[i] = 0x00101010;
    }


    /*
    // Debug mouse input
    if (mouse_x >= 0 && mouse_x < FB_WIDTH && mouse_y >= 0 && mouse_y < FB_HEIGHT) {
        if (mouse_left) {
            framebuffer[mouse_y * FB_WIDTH + mouse_x] = 0x0000FF00;
            printf("Touch: x=%d, y=%d\n", mouse_x, mouse_y);
        } else {
            framebuffer[mouse_y * FB_WIDTH + mouse_x] = 0x00FF0000;
        }
    }*/
}

void RuntimeInit() {
    InitSystem();
    //InitVRAM();
    InitKeypadAndTouchpad();

    //InitRTC();
    //InitApplication();

    //Fonts_Init();
    //Font_InitManager(FONT_SYSTEM, HEAP_ID_APPLICATION);
    //Font_InitManager(FONT_MESSAGE, HEAP_ID_APPLICATION);
    //Font_InitManager(FONT_UNOWN, HEAP_ID_APPLICATION);

    //Timer_Start();

    // ApplicationManagerTemplate.init
    FieldSystem *fs = InitFieldSystem();
    printf("FieldSystem initialized\n");

    printf("Starting the pocket monster watch.... No need to worry!\n");
    createPoketch(fs);
    printf("Success!\n");
}

void RuntimeUpdate() {
    static int cc = 0;
    static int sc = 0;

    if (cc % 60 == 0) {
        cc = 0;
        sc++;
        printf("Running... %d seconds\n", sc);
    }
    cc++;

    ReadKeypadAndTouchpad();

    //RunApplication();

    SysTaskManager_ExecuteTasks(gSystem.mainTaskMgr);
    SysTaskManager_ExecuteTasks(gSystem.printTaskMgr);

    //UpdateRTC();

    SysTaskManager_ExecuteTasks(gSystem.printTaskMgr);

    //OS_WaitIrq(TRUE, OS_IE_V_BLANK);

    // On IRq:
    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);

    RuntimeRender();

    SysTaskManager_ExecuteTasks(gSystem.postVBlankTaskMgr);
}
