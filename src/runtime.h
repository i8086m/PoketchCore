#pragma once


typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t touch;
} TPData;

void Runtime_Init();

void Runtime_Update();

void Runtime_SetTouchpadPosition(uint16_t x, uint16_t y);

void Runtime_SetTouchpadTouch(uint16_t isTouching);
