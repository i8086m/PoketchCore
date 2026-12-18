#include "nitro/spi/pm.h"


static PMBackLightSwitch backlightState;


void PM_SetBackLight(PMLCDTarget target, const PMBackLightSwitch status) {
    backlightState = status;
}

PMBackLightSwitch PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom) {
    if (top != NULL) *top = PM_BACKLIGHT_ON;
    if (bottom != NULL) *bottom = backlightState;
}
