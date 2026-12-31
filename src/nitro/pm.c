#include "nitro/pm.h"


static PMBackLightSwitch backlightState;


void PM_SetBackLight(PMLCDTarget target, const PMBackLightSwitch status) {
    backlightState = status;
}

void PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom) {
    if (top != nullptr) *top = PM_BACKLIGHT_ON;
    if (bottom != nullptr) *bottom = backlightState;
}
