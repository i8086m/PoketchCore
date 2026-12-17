#include "system.h"

#include "nitro/pad/pad.h"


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
    gSystem.buttonMode = 0;
    gSystem.heldKeysRaw = 0;
    gSystem.pressedKeysRaw = 0;
    gSystem.pressedKeysRepeatableRaw = 0;
    gSystem.heldKeys = 0;
    gSystem.pressedKeys = 0;
    gSystem.pressedKeysRepeatable = 0;
    gSystem.autorepeatTimer = 0;
    gSystem.autorepeatRate = 4;
    gSystem.autorepeatDelay = 8;
    gSystem.touchX = 0;
    gSystem.touchY = 0;
    gSystem.touchPressed = 0;
    gSystem.touchHeld = 0;
    gSystem.touchAutoSampling = FALSE;
}


void ReadKeypadAndTouchpad() {
    TPData tpRaw;
    TPData tp;

    const u32 padRead = PAD_Read();

    gSystem.pressedKeysRaw = padRead & (padRead ^ gSystem.heldKeysRaw);
    gSystem.pressedKeysRepeatableRaw = gSystem.pressedKeysRaw;

    if (padRead != 0 && gSystem.heldKeysRaw == padRead) {
        if (--gSystem.autorepeatTimer == 0) {
            gSystem.pressedKeysRepeatableRaw = padRead;
            gSystem.autorepeatTimer = gSystem.autorepeatRate;
        }
    } else {
        gSystem.autorepeatTimer = gSystem.autorepeatDelay;
    }

    gSystem.heldKeysRaw = padRead;

    gSystem.pressedKeys = gSystem.pressedKeysRaw;
    gSystem.heldKeys = gSystem.heldKeysRaw;
    gSystem.pressedKeysRepeatable = gSystem.pressedKeysRepeatableRaw;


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

