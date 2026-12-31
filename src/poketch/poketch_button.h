#ifndef POKEPLATINUM_POKETCH_BUTTON_H
#define POKEPLATINUM_POKETCH_BUTTON_H


#include "platinum/touch_screen.h"

#define BUTTON_TIMER_MAX                     0xffff
#define BUTTON_MANAGER_NUM_TIMERS_PER_BUTTON 2

typedef void (*PoketchButtonCallback)(uint32_t, uint32_t, uint32_t, void *);

enum ButtonManagerState {
    BUTTON_MANAGER_STATE_NULL = 0,
    BUTTON_MANAGER_STATE_TOUCH,
    BUTTON_MANAGER_STATE_DRAGGING,
    BUTTON_MANAGER_STATE_TAP,
    BUTTON_MANAGER_STATE_DOUBLE_TAP,
    BUTTON_MANAGER_STATE_TIMER0,
    BUTTON_MANAGER_STATE_TIMER1,
    BUTTON_MANAGER_STATE_REPEAT,
};

/** Button states similar to a game input */
enum ButtonTouchState {
    BUTTON_TOUCH_RELEASED = 0, //!< down last frame, up this frame
    BUTTON_TOUCH_PRESSED, //!< up last frame, down this frame
    BUTTON_TOUCH_DOWN, //!< down last frame, down this frame
};

/** States in the Button State Machine */
enum ButtonEventState {
    BUTTON_STATE_IDLE = 0,
    BUTTON_STATE_TAP,
    BUTTON_STATE_CHECK_DOUBLE_TAP,
    BUTTON_STATE_DOUBLE_TAP,
    BUTTON_STATE_RESET,
};

typedef struct PoketchButton {
    uint8_t state;
    uint8_t screenTouched;
    uint8_t prevScreenTouched;
    uint8_t unused;
    uint16_t timer;
    uint16_t doubleTapTime;
    uint16_t timerDurations[BUTTON_MANAGER_NUM_TIMERS_PER_BUTTON];
    uint16_t repeatTime;
} PoketchButton;

typedef struct PoketchButtonManager {
    const TouchScreenHitTable *hitTable;
    PoketchButtonCallback callback;
    uint32_t numButtons;
    void *buttonCallbackData;
    PoketchButton *buttons;
} PoketchButtonManager;

PoketchButtonManager *PoketchButtonManager_New(const TouchScreenHitTable *hitTable, uint32_t numButtons, PoketchButtonCallback callback, void *callbackData);

void PoketchButtonManager_Free(PoketchButtonManager *buttonManager);

void PoketchButtonManager_Update(PoketchButtonManager *buttonManager);

void PoketchButtonManager_SetButtonTimer(PoketchButtonManager *buttonManager, uint32_t buttonIndex, uint32_t timerIndex, uint16_t time);

void PoketchButtonManager_SetRepeatTime(PoketchButtonManager *buttonManager, uint32_t index, uint16_t repeatTime);

void PoketchButtonManager_ResetButtonState(PoketchButtonManager *buttonManager, uint32_t index);

#endif // POKEPLATINUM_POKETCH_BUTTON_H
