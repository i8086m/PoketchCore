#pragma once


#include <nitro/types.h>

typedef enum {
    PM_LCD_BOTTOM = 1,
} PMLCDTarget;

typedef enum {
    PM_BACKLIGHT_OFF = 0,
    PM_BACKLIGHT_ON = 1
} PMBackLightSwitch;

typedef void (*PMCallback)(u32 result, void *arg);


void PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch status);

PMBackLightSwitch PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom);
