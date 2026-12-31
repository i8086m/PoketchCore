#pragma once


typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t touch;
} TPData;

void setTouchpadPosition(uint16_t x, uint16_t y);

void setTouchpadTouch(uint16_t isTouching);

void RuntimeInit();

void RuntimeUpdate();
