#include "touch_screen.h"

#include <nitro.h>
#include <string.h>

#include "system.h"


static bool IsTouchInCircle(const TouchScreenHitTable *hitTable, uint32_t touchX, uint32_t touchY) {
    touchX = (hitTable->circle.x - touchX) * (hitTable->circle.x - touchX);
    touchY = (hitTable->circle.y - touchY) * (hitTable->circle.y - touchY);

    if (touchX + touchY < (hitTable->circle.r * hitTable->circle.r)) {
        return TRUE;
    }

    return FALSE;
}

static bool IsTouchInRectangle(const TouchScreenHitTable *hitTable, uint32_t touchX, uint32_t touchY) {
    if ((touchX - hitTable->rect.left < hitTable->rect.right - hitTable->rect.left) & (
            touchY - hitTable->rect.top < hitTable->rect.bottom - hitTable->rect.top)) {
        return TRUE;
    }

    return FALSE;
}

bool TouchScreen_LocationHeld(const TouchScreenHitTable *hitTable) {
    if (gSystem.touchHeld) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        }
        return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
    }

    return FALSE;
}

bool TouchScreen_LocationPressed(const TouchScreenHitTable *hitTable) {
    if (gSystem.touchPressed) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        }
        return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
    }

    return FALSE;
}

bool TouchScreen_Touched() {
    return gSystem.touchHeld;
}

bool TouchScreen_Tapped() {
    return gSystem.touchPressed;
}

bool TouchScreen_GetHoldState(uint32_t *x, uint32_t *y) {
    if (gSystem.touchHeld) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}

bool TouchScreen_GetTapState(uint32_t *x, uint32_t *y) {
    if (gSystem.touchPressed) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}
