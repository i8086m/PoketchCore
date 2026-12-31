#pragma once


#include "platinum/sys_task_manager.h"


typedef struct System {
    SysTaskManager *mainTaskMgr;
    SysTaskManager *vBlankTaskMgr;
    SysTaskManager *postVBlankTaskMgr;
    uint32_t heldKeys;
    uint16_t touchX;
    uint16_t touchY;
    uint16_t touchPressed;
    uint16_t touchHeld;
} System;

extern System gSystem;

void System_Init();

void System_SetTouchpadState(uint16_t x, uint16_t y, uint16_t touch);
