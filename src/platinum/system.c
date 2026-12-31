#include "platinum/system.h"


#include "platinum/heap.h"
#include "platinum/sys_task_manager.h"
#include "nitro/file.h"

#define MAIN_TASK_MAX        160
#define VBLANK_TASK_MAX      32
#define POST_VBLANK_TASK_MAX 32


System gSystem;


void System_Init() {
    gSystem.mainTaskMgr = SysTaskManager_Init(MAIN_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(MAIN_TASK_MAX)));
    gSystem.vBlankTaskMgr = SysTaskManager_Init(VBLANK_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(VBLANK_TASK_MAX)));
    gSystem.postVBlankTaskMgr = SysTaskManager_Init(POST_VBLANK_TASK_MAX, Heap_Alloc(SysTaskManager_GetRequiredSize(POST_VBLANK_TASK_MAX)));
}

void System_SetTouchpadState(const uint16_t x, const uint16_t y, const uint16_t touch) {
    gSystem.touchX = x;
    gSystem.touchY = y;
    gSystem.touchPressed = (uint16_t) (touch & (touch ^ gSystem.touchHeld));
    gSystem.touchHeld = touch;
}
