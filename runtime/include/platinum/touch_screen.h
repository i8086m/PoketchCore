#pragma once

#define TOUCHSCREEN_TABLE_TERMINATOR 0xff
#define TOUCHSCREEN_USE_CIRCLE       0xfe
#define TOUCHSCREEN_INPUT_NONE       -1

enum TouchScreenButtonState {
    TOUCH_BUTTON_NOT_PRESSED = -1,
    TOUCH_BUTTON_PRESSED,
    TOUCH_BUTTON_RELEASED,
    TOUCH_BUTTON_HELD,
    TOUCH_BUTTON_HELD_OUT_OF_BOUNDS
};

/**
 * These two structs represent regions that can be checked on the touch screen.
 * The first struct, TouchScreenRect, is for strictly rectangular regions.
 * The second struct, TouchScreenHitTable, is for rectangles OR circles.
 * To enable circle mode, set the 'code' value to TOUCHSCREEN_USE_CIRCLE.
 */
typedef union {
    struct {
        uint8_t top;
        uint8_t bottom;
        uint8_t left;
        uint8_t right;
    } rect;

    struct {
        uint8_t code;
        uint8_t x;
        uint8_t y;
        uint8_t r;
    } circle;
} TouchScreenRect, TouchScreenHitTable;

bool TouchScreen_LocationHeld(const TouchScreenHitTable *hitTable);

bool TouchScreen_LocationPressed(const TouchScreenHitTable *hitTable);

bool TouchScreen_Touched();

/**
 * @brief Check if the touch screen is tapped.
 *
 * @return TRUE if the touch screen is tapped, FALSE otherwise.
 */
bool TouchScreen_Tapped();

bool TouchScreen_GetHoldState(uint32_t *x, uint32_t *y);

bool TouchScreen_GetTapState(uint32_t *x, uint32_t *y);
