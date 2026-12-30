#include "touch_screen.h"

#include <nitro.h>
#include <string.h>

#include "system.h"


static BOOL IsTouchInCircle(const TouchScreenHitTable *hitTable, uint32_t touchX, uint32_t touchY) {
    touchX = (hitTable->circle.x - touchX) * (hitTable->circle.x - touchX);
    touchY = (hitTable->circle.y - touchY) * (hitTable->circle.y - touchY);

    if (touchX + touchY < (hitTable->circle.r * hitTable->circle.r)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL IsTouchInRectangle(const TouchScreenHitTable *hitTable, uint32_t touchX, uint32_t touchY) {
    if ((touchX - hitTable->rect.left < hitTable->rect.right - hitTable->rect.left) & (
            touchY - hitTable->rect.top < hitTable->rect.bottom - hitTable->rect.top)) {
        return TRUE;
    }

    return FALSE;
}

BOOL TouchScreen_LocationHeld(const TouchScreenHitTable *hitTable) {
    if (gSystem.touchHeld) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        }
        return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
    }

    return FALSE;
}

BOOL TouchScreen_LocationPressed(const TouchScreenHitTable *hitTable) {
    if (gSystem.touchPressed) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        }
        return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
    }

    return FALSE;
}

BOOL TouchScreen_Touched() {
    return gSystem.touchHeld;
}

BOOL TouchScreen_Tapped() {
    return gSystem.touchPressed;
}

BOOL TouchScreen_GetHoldState(uint32_t *x, uint32_t *y) {
    if (gSystem.touchHeld) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}

BOOL TouchScreen_GetTapState(uint32_t *x, uint32_t *y) {
    if (gSystem.touchPressed) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}
