#include <nitro/nitro/spi/ARM9/pm.h>

u32 PM_SetBackLightAsync(PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void *arg) {
    return 0;
}

u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch status) {
    return 0;
}

u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom) {
    return 0;
}
