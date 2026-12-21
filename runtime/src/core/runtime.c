#include "core/runtime.h"

#include <stdio.h>

#include "field_system.h"
#include "font.h"
#include "nitro/types.h"
#include "heap.h"
#include "field/field_system.h"
#include "pokeradar.h"
#include "system.h"
#include "vars_flags.h"
#include "applications/poketch/unavailable/graphics.h"
#include "core/rocket/rocket.h"


static TPData tpData = {.x = 0, .y = 0, .touch = 0,};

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



static NNSG2dOamManagerInstance sPoketchScreenOam;

static void PoketchScreenOam_Init(int subOamStart, int subOamCount, int subAffineOamStart, int subAffineOamCount) {
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstance(&sPoketchScreenOam, subOamStart, subOamCount, subAffineOamStart, subAffineOamCount, NNS_G2D_OAMTYPE_SUB);
}


void createPoketch(FieldSystem *fieldSystem) {
    Poketch *poketch = SaveData_GetPoketch(fieldSystem->saveData);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    if (Poketch_IsEnabled(poketch)) {
        //Overlay_LoadByID(FS_OVERLAY_ID(poketch), 2);
        PoketchSystem_Create(fieldSystem, &fieldSystem->poketchSystem, fieldSystem->saveData, fieldSystem->bgConfig, &sPoketchScreenOam);
    } else {
        // The Pokétch is difficult to obtain!?
        //Overlay_LoadByID(FS_OVERLAY_ID(poketch_unavailable), 2);
        PoketchUnavailableScreen_Init(fieldSystem->bgConfig);
    }
}


static void RuntimeRender() {
    rocketRenderFrame();

    // Mouse pointer for debug
    if (tpData.x < ROCKET_DISPLAY_WIDTH && tpData.y < ROCKET_DISPLAY_HEIGHT) {
        if (tpData.touch) {
            rocketFramebuffer[tpData.y * ROCKET_DISPLAY_WIDTH + tpData.x] = 0x0000FF00;
        } else {
            rocketFramebuffer[tpData.y * ROCKET_DISPLAY_WIDTH + tpData.x] = 0x00FF0000;
        }
    }
}


void RuntimeInit() {
    InitSystem();

    InitKeypadAndTouchpad();

    //InitRTC();

    PoketchScreenOam_Init(0, 128, 0, 32);

    Fonts_Init();
    Font_InitManager(FONT_SYSTEM, HEAP_ID_APPLICATION);
    Font_InitManager(FONT_MESSAGE, HEAP_ID_APPLICATION);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_APPLICATION);
    Font_InitManager(FONT_UNOWN, HEAP_ID_APPLICATION);

    //Timer_Start();

    FieldSystem *fs = InitFieldSystem();
    printf("FieldSystem initialized\n");

    printf("Starting the pocket monster watch.... No need to worry!\n");
    createPoketch(fs);
    printf("Success!\n");
}

void RuntimeUpdate() {
    SetTouchpad(tpData.x, tpData.y, tpData.touch);

    //RunApplication();

    SysTaskManager_ExecuteTasks(gSystem.mainTaskMgr);
    SysTaskManager_ExecuteTasks(gSystem.printTaskMgr);

    //UpdateRTC();

    SysTaskManager_ExecuteTasks(gSystem.printTaskMgr);

    //OS_WaitIrq(TRUE, OS_IE_V_BLANK);

    // On IRq:
    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);

    NNS_G2dApplyAndResetOamManagerBuffer(&sPoketchScreenOam);

    RuntimeRender();

    SysTaskManager_ExecuteTasks(gSystem.postVBlankTaskMgr);
}
