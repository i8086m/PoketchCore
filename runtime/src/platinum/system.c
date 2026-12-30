#include "system.h"


#include "heap.h"
#include "sys_task_manager.h"
#include "nitro/fs/file.h"

#define MAIN_TASK_MAX        160
#define VBLANK_TASK_MAX      32
#define POST_VBLANK_TASK_MAX 32
#define PRINT_TASK_MAX       4


System gSystem;


void InitSystem() {
    gSystem.mainTaskMgr = SysTaskManager_Init(MAIN_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(MAIN_TASK_MAX)));
    gSystem.vBlankTaskMgr = SysTaskManager_Init(VBLANK_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(VBLANK_TASK_MAX)));
    gSystem.postVBlankTaskMgr = SysTaskManager_Init(POST_VBLANK_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(POST_VBLANK_TASK_MAX)));
    gSystem.printTaskMgr = SysTaskManager_Init(PRINT_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(PRINT_TASK_MAX)));
}


void InitKeypadAndTouchpad() {
    gSystem.touchX = 0;
    gSystem.touchY = 0;
    gSystem.touchPressed = 0;
    gSystem.touchHeld = 0;
}


void SetTouchpad(const u16 x, const u16 y, const u16 touch) {
    gSystem.touchX = x;
    gSystem.touchY = y;
    gSystem.touchPressed = (u16) (touch & (touch ^ gSystem.touchHeld));
    gSystem.touchHeld = touch;
}
