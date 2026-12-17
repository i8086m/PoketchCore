#pragma once


#include "sys_task_manager.h"

typedef void (*Callback)(void *);


// Used by friendship checker's debug code
#define PAD_BUTTON_B 0x0

typedef struct System {
    SysTaskManager *mainTaskMgr;
    SysTaskManager *vBlankTaskMgr;
    SysTaskManager *postVBlankTaskMgr;
    SysTaskManager *printTaskMgr;
    u32 heldKeys;
    u16 touchX;
    u16 touchY;
    u16 touchPressed;
    u16 touchHeld;
} System;

extern System gSystem;

void InitSystem();

void InitKeypadAndTouchpad();

void SetTouchpad(u16 x, u16 y, u16 touch);
