#include "system.h"


#include "heap.h"
#include "sys_task_manager.h"
#include "nitro/fs/file.h"
#include "nitro/spi/tp.h"

#define MAIN_TASK_MAX        160
#define VBLANK_TASK_MAX      32
#define POST_VBLANK_TASK_MAX 32
#define PRINT_TASK_MAX       4


System gSystem;


void InitSystem() {
    gSystem.mainTaskMgr = SysTaskManager_Init(MAIN_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(MAIN_TASK_MAX), 4));
    gSystem.vBlankTaskMgr = SysTaskManager_Init(VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(VBLANK_TASK_MAX), 4));
    gSystem.postVBlankTaskMgr = SysTaskManager_Init(POST_VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(POST_VBLANK_TASK_MAX), 4));
    gSystem.printTaskMgr = SysTaskManager_Init(PRINT_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(PRINT_TASK_MAX), 4));
}


void InitKeypadAndTouchpad() {
    gSystem.touchX = 0;
    gSystem.touchY = 0;
    gSystem.touchPressed = 0;
    gSystem.touchHeld = 0;
    gSystem.touchAutoSampling = FALSE;
}


void ReadKeypadAndTouchpad() {
    TPData tpRaw;
    TPData tp;

    /*
    if (gSystem.touchAutoSampling == FALSE) {
        while (TP_RequestRawSampling(&tpRaw) != FALSE);
    } else {
        TP_GetLatestRawPointInAuto(&tpRaw);
    }*/

    //TP_GetCalibratedPoint(&tp, &tpRaw);


    if (tp.validity == TP_VALIDITY_VALID) {
        gSystem.touchX = tp.x;
        gSystem.touchY = tp.y;
    } else {
        if (gSystem.touchHeld) {
            switch (tp.validity) {
                case TP_VALIDITY_INVALID_X:
                    gSystem.touchY = tp.y;
                    break;
                case TP_VALIDITY_INVALID_Y:
                    gSystem.touchX = tp.x;
                    break;
                case TP_VALIDITY_INVALID_XY:
                    break;
                default:
                    break;
            }
        } else {
            tp.touch = 0;
        }
    }

    gSystem.touchPressed = (u16) (tp.touch & (tp.touch ^ gSystem.touchHeld));
    gSystem.touchHeld = tp.touch;
}

