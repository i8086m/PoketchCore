#pragma once


#include <nitro/types.h>

typedef enum {
    PM_LCD_TOP = 0,
    PM_LCD_BOTTOM = 1,
    PM_LCD_ALL = 2
} PMLCDTarget;

typedef enum {
    PM_BACKLIGHT_OFF = 0,
    PM_BACKLIGHT_ON = 1
} PMBackLightSwitch;

typedef void (*PMCallback)(u32 result, void *arg);


u32 PM_SetBackLightAsync(PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void *arg);

u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch status);

u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom);
