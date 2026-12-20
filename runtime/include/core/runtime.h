#pragma once


typedef struct {
    u16 x;
    u16 y;
    u16 touch;
} TPData;

void setTouchpadPosition(u16 x, u16 y);

void setTouchpadTouch(u16 isTouching);

void RuntimeInit();

void RuntimeUpdate();
