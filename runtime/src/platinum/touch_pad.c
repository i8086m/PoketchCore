#include "touch_pad.h"

#include <nitro.h>
#include <stdio.h>


typedef struct {
    u16 touchPadEnabled;
    u32 autoSamplingFrequency;
} TouchPadState;

static TouchPadState touchPadState;

void EnableTouchPad() {
    touchPadState.touchPadEnabled = TRUE;
}

void DisableTouchPad() {
    touchPadState.touchPadEnabled = FALSE;
}

void InitializeTouchPad(const u32 autoSamplingFrequency) {
    touchPadState.autoSamplingFrequency = autoSamplingFrequency;
}
