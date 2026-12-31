#pragma once


typedef enum {
    PM_LCD_BOTTOM = 1,
} PMLCDTarget;

typedef enum {
    PM_BACKLIGHT_OFF = 0,
    PM_BACKLIGHT_ON = 1
} PMBackLightSwitch;


void PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch status);

void PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom);
