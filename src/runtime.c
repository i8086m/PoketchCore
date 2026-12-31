#include "runtime.h"
#include "platinum/timer.h"

#include <stdio.h>

#include "platinum/field_system.h"
#include "platinum/font.h"
#include "global.h"
#include "platinum/field/field_system.h"
#include "platinum/system.h"
#include "poketch/unavailable/graphics.h"
#include "rocket/rocket.h"


static TPData tpData = {.x = 0, .y = 0, .touch = 0,};

void setTouchpadData(const uint16_t x, const uint16_t y, const uint16_t isTouching) {
    tpData.x = x;
    tpData.y = y;
    tpData.touch = isTouching;
}

void setTouchpadPosition(const uint16_t x, const uint16_t y) {
    tpData.x = x;
    tpData.y = y;
}

void setTouchpadTouch(const uint16_t isTouching) {
    tpData.touch = isTouching;
}



static NNSG2dOamManagerInstance sPoketchScreenOam;

static void PoketchScreenOam_Init(int subOamStart, int subOamCount, int subAffineOamStart, int subAffineOamCount) {
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstance(&sPoketchScreenOam, subOamStart, subOamCount, subAffineOamStart, subAffineOamCount, NNS_G2D_OAMTYPE_SUB);
}


void createPoketch(FieldSystem *fieldSystem) {
    Poketch *poketch = SaveData_GetPoketch();

    if (Poketch_IsEnabled(poketch)) {
        PoketchSystem_Create(fieldSystem, &fieldSystem->poketchSystem, fieldSystem->bgConfig, &sPoketchScreenOam);
    } else {
        // The Pokétch is difficult to obtain!?
        PoketchUnavailableScreen_Init(fieldSystem->bgConfig);
    }
}


static void RuntimeRender() {
    rocketRenderFrame();
}


void RuntimeInit() {
    rocketInit();
    InitSystem();

    InitKeypadAndTouchpad();

    //InitRTC();

    PoketchScreenOam_Init(0, 128, 0, 32);

    Fonts_Init();
    Font_InitManager(FONT_SYSTEM);
    Font_InitManager(FONT_MESSAGE);
    Font_InitManager(FONT_SUBSCREEN);
    Font_InitManager(FONT_UNOWN);

    Timer_Init();

    FieldSystem *fs = InitFieldSystem();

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

    //OS_WaitIrq(true, OS_IE_V_BLANK);

    // On IRq:
    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);

    NNS_G2dApplyAndResetOamManagerBuffer(&sPoketchScreenOam);

    RuntimeRender();

    SysTaskManager_ExecuteTasks(gSystem.postVBlankTaskMgr);
}
