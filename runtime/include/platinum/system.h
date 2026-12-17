#pragma once

#include "constants/heap.h"
#include "constants/system.h"

#include "sys_task_manager.h"

typedef void (*Callback)(void *);

typedef void (*UnkCallback)();

enum ButtonMode {
    BUTTON_MODE_NORMAL = 0,
    BUTTON_MODE_START_IS_X = 1,
    BUTTON_MODE_SWAP_XY = 2,
    BUTTON_MODE_L_IS_A = 3,
};

enum SleepType {
    SLEEP_TYPE_SAVE_DATA = 1,
};


// Dummy, remove after dealing with render_text.c

#define PAD_BUTTON_A 0x0001
#define PAD_BUTTON_B 0x0002
#define JOY_NEW(buttons) FALSE
#define JOY_HELD(buttons) FALSE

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
    u8 touchAutoSampling;
} System;

extern System gSystem;

void InitSystem();

void InitKeypadAndTouchpad();

void ReadKeypadAndTouchpad();
