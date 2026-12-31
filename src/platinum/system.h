#pragma once


#include "platinum/sys_task_manager.h"

// Used by friendship checker's debug code
#define PAD_BUTTON_B 0x0

typedef struct System {
    SysTaskManager *mainTaskMgr;
    SysTaskManager *vBlankTaskMgr;
    SysTaskManager *postVBlankTaskMgr;
    SysTaskManager *printTaskMgr;
    uint32_t heldKeys;
    uint16_t touchX;
    uint16_t touchY;
    uint16_t touchPressed;
    uint16_t touchHeld;
} System;

extern System gSystem;

void InitSystem();

void InitKeypadAndTouchpad();

void SetTouchpad(uint16_t x, uint16_t y, uint16_t touch);
