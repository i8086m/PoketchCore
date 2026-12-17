#include "touch_pad.h"

#include <nitro.h>
#include <stdio.h>

enum TouchPadMode {
    TOUCH_PAD_MODE_INACTIVE = 0,
    TOUCH_PAD_MODE_ACTIVE,
};

typedef struct {
    u16 touchPadMode;
    u16 touchPadDisabled;
    u32 autoSamplingFrequency;
} TouchPadState;

static TouchPadState touchPadState;

void EnableTouchPad() {
    printf("EnableTouchPad called: enabling touchpad!\n");

    touchPadState.touchPadMode = TOUCH_PAD_MODE_ACTIVE;
    touchPadState.touchPadDisabled = FALSE;
}

void DisableTouchPad() {
    printf("DisableTouchPad called: disabling touchpad!\n");
    touchPadState.touchPadMode = TOUCH_PAD_MODE_INACTIVE;
    touchPadState.touchPadDisabled = TRUE;
}

void InitializeTouchPad(const u32 autoSamplingFrequency) {
    touchPadState.autoSamplingFrequency = autoSamplingFrequency;
    EnableTouchPad();
}
