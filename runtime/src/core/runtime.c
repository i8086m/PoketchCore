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

static TPData tpData = {
    .x = 0,
    .y = 0,
    .touch = 0,
};

void setTouchpadData(const u16 x, const u16 y, const u16 isTouching) {
    tpData.x = x;
    tpData.y = y;
    tpData.touch = isTouching;
}

void setTouchpadPosition(const u16 x, const u16 y) {
    tpData.x = x;
    tpData.y = y;
}

void setTouchpadTouch(const u16 isTouching) {
    tpData.touch = isTouching;
}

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

    if (tpData.x < FB_WIDTH && tpData.y < FB_HEIGHT) {
        if (tpData.touch) {
            framebuffer[tpData.y * FB_WIDTH + tpData.x] = 0x0000FF00;
        } else {
            framebuffer[tpData.y * FB_WIDTH + tpData.x] = 0x00FF0000;
        }
    }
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

    SetTouchpad(tpData.x, tpData.y, tpData.touch);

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
