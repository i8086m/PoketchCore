#include "runtime.h"
#include "platinum/timer.h"


#include "platinum/font.h"
#include "global.h"
#include "nitro/g2d/g2d_OAM.h"
#include "platinum/system.h"
#include "poketch/poketch_system.h"
#include "poketch/unavailable/graphics.h"
#include "rocket/rocket.h"


static TPData sTouchpadData;
static Poketch sPoketch;
static BgConfig sBgConfig;
static NNSG2dOamManagerInstance sOamManager;


void Runtime_Init() {
    Rocket_Init();
    System_Init();
    Timer_Init();

    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstance(&sOamManager, 0, 128, 0, 32, NNS_G2D_OAMTYPE_SUB);

    Fonts_Init();
    Font_InitManager(FONT_SYSTEM);
    Font_InitManager(FONT_SUBSCREEN);

    Poketch_Init(&sPoketch);

    if (Poketch_IsEnabled(&sPoketch)) {
        PoketchSystem_Create(&sPoketch, &sBgConfig, &sOamManager);
    } else {
        // The Pokétch is difficult to obtain!?
        PoketchUnavailableScreen_Init(&sBgConfig);
    }
}

void Runtime_Update() {
    static bool oddFrame = false;

    oddFrame = !oddFrame;
    if (oddFrame) {
        System_SetTouchpadState(sTouchpadData.x, sTouchpadData.y, sTouchpadData.touch);
        SysTaskManager_ExecuteTasks(gSystem.mainTaskMgr);
    }

    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);

    if (oddFrame) {
        SysTaskManager_ExecuteTasks(gSystem.postVBlankTaskMgr);
    } else {
        NNS_G2dApplyAndResetOamManagerBuffer(&sOamManager);
    }

    Rocket_RenderFrame();
}

void Runtime_SetTouchpadPosition(const uint16_t x, const uint16_t y) {
    sTouchpadData.x = x;
    sTouchpadData.y = y;
}

void Runtime_SetTouchpadTouch(const uint16_t isTouching) {
    sTouchpadData.touch = isTouching;
}
