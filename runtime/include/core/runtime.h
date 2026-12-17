#pragma once

#define FB_WIDTH  256
#define FB_HEIGHT 192
#define FPS       60

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
} TPData;


void setTouchpadPosition(u16 x, u16 y);

void setTouchpadTouch(u16 isTouching);

void RuntimeInit();

void RuntimeUpdate();

uint32_t *getFramebuffer();
