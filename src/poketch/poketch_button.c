#include "poketch/poketch_button.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/heap.h"
#include "platinum/touch_screen.h"

static void PoketchButton_Init(PoketchButton *button);

static void PoketchButton_ChangeState(PoketchButton *button, enum ButtonEventState state);

static void PoketchButton_IncrementTimer(PoketchButton *button);

static uint32_t PoketchButton_CheckTimers(PoketchButton *button);

static uint32_t Button_OnIdle(PoketchButton *button, bool touched, bool tapped);

static uint32_t Button_OnPressed(PoketchButton *button, bool touched, bool tapped);

static uint32_t Button_OnCheckDoubleTap(PoketchButton *button, bool touched, bool tapped);

static uint32_t Button_OnDoubleTap(PoketchButton *button, bool touched, bool tapped);

static uint32_t Button_OnReset(PoketchButton *button, bool touched, bool tapped);

PoketchButtonManager *PoketchButtonManager_New(const TouchScreenHitTable *hitTable, uint32_t numButtons, PoketchButtonCallback callback, void *callbackData) {
    GF_ASSERT(numButtons > 0);

    PoketchButtonManager *buttonManager = Heap_Alloc(sizeof(PoketchButtonManager));

    if (buttonManager) {
        buttonManager->callback = callback;
        buttonManager->hitTable = hitTable;
        buttonManager->numButtons = numButtons;
        buttonManager->buttonCallbackData = callbackData;
        buttonManager->buttons = Heap_Alloc(sizeof(PoketchButton) * numButtons);

        if (buttonManager->buttons) {
            for (uint32_t i = 0; i < numButtons; i++) {
                PoketchButton_Init(&buttonManager->buttons[i]);
            }
        } else {
            Heap_Free(buttonManager);
            buttonManager = nullptr;
        }
    }

    return buttonManager;
}

void PoketchButtonManager_Free(PoketchButtonManager *buttonManager) {
    GF_ASSERT(buttonManager);
    Heap_Free(buttonManager->buttons);
    Heap_Free(buttonManager);
}

// These functions all return ButtonManagerState values.
typedef uint32_t (*const ButtonEvent[])(PoketchButton *button, bool touched, bool tapped);

static ButtonEvent sButtonEvents = {
    Button_OnIdle,
    Button_OnPressed,
    Button_OnCheckDoubleTap,
    Button_OnDoubleTap,
    Button_OnReset
};

void PoketchButtonManager_Update(PoketchButtonManager *buttonManager) {
    bool touched, tapped;
    uint32_t i, buttonState, touchState;

    touched = TouchScreen_Touched();

    // If we touched the screen this frame, check the location and update the button states accordingly
    if (touched) {
        tapped = TouchScreen_Tapped();

        for (i = 0; i < buttonManager->numButtons; i++) {
            buttonManager->buttons[i].prevScreenTouched = buttonManager->buttons[i].screenTouched;

            if (buttonManager->buttons[i].screenTouched) {
                buttonManager->buttons[i].screenTouched = TouchScreen_LocationHeld(&buttonManager->hitTable[i]);
            } else {
                buttonManager->buttons[i].screenTouched = TouchScreen_LocationPressed(&buttonManager->hitTable[i]);
            }
        }
        // Didn't touch the screen--just update the button states
    } else {
        tapped = false;

        for (i = 0; i < buttonManager->numButtons; i++) {
            buttonManager->buttons[i].prevScreenTouched = buttonManager->buttons[i].screenTouched;
            buttonManager->buttons[i].screenTouched = false;
        }
    }

    // Call Buttons's state machine function, and then optionally the button manager's currently set callback after that.
    for (i = 0; i < buttonManager->numButtons; i++) {
        buttonState = sButtonEvents[buttonManager->buttons[i].state](&buttonManager->buttons[i], touched, tapped);

        if (buttonManager->buttons[i].screenTouched != buttonManager->buttons[i].prevScreenTouched) {
            touchState = buttonManager->buttons[i].screenTouched;
        } else {
            touchState = BUTTON_TOUCH_DOWN;
        }

        // We only call the button manager's callback once per update, and only if a button's state changed
        if (buttonState != BUTTON_MANAGER_STATE_NULL || touchState != BUTTON_TOUCH_DOWN) {
            buttonManager->callback(i, buttonState, touchState, buttonManager->buttonCallbackData);
            break;
        }
    }

    // Call the state functions for the rest of the buttons
    for (i++; i < buttonManager->numButtons; i++) {
        sButtonEvents[buttonManager->buttons[i].state](&buttonManager->buttons[i], touched, tapped);
    }
}

void PoketchButtonManager_SetButtonTimer(PoketchButtonManager *buttonManager, uint32_t buttonIndex, uint32_t timerIndex, uint16_t time) {
    buttonManager->buttons[buttonIndex].timerDurations[timerIndex] = time;
}

void PoketchButtonManager_SetRepeatTime(PoketchButtonManager *buttonManager, uint32_t index, uint16_t repeatTime) {
    buttonManager->buttons[index].repeatTime = repeatTime;
}

void PoketchButtonManager_ResetButtonState(PoketchButtonManager *buttonManager, uint32_t index) {
    buttonManager->buttons[index].timer = 0;
    buttonManager->buttons[index].state = BUTTON_STATE_RESET;
}

static void PoketchButton_Init(PoketchButton *button) {
    button->state = BUTTON_STATE_IDLE;
    button->screenTouched = false;
    button->prevScreenTouched = false;
    button->timer = 0;
    button->doubleTapTime = 0;

    for (uint32_t i = 0; i < BUTTON_MANAGER_NUM_TIMERS_PER_BUTTON; i++) {
        button->timerDurations[i] = 0;
    }

    button->repeatTime = 0;
}

/** Use enum ButtonEventState for state input. */
static void PoketchButton_ChangeState(PoketchButton *button, enum ButtonEventState state) {
    button->state = state;
    button->timer = 0;
}

/** Use enum ButtonEventState for state input. */
static void PoketchButton_ChangeState_NoReset(PoketchButton *button, enum ButtonEventState state) {
    button->state = state;
}

static void PoketchButton_IncrementTimer(PoketchButton *button) {
    if (button->timer < BUTTON_TIMER_MAX) {
        button->timer++;
    }
}

static uint32_t PoketchButton_CheckTimers(PoketchButton *button) {
    for (uint32_t i = 0; i < BUTTON_MANAGER_NUM_TIMERS_PER_BUTTON; i++) {
        if (button->timerDurations[i] == button->timer) {
            return BUTTON_MANAGER_STATE_TIMER0 + i;
        }
    }

    return BUTTON_MANAGER_STATE_NULL;
}

static uint32_t Button_OnIdle(PoketchButton *button, bool touched, bool tapped) {
    if (button->screenTouched) {
        if (tapped) {
            PoketchButton_ChangeState(button, BUTTON_STATE_TAP);
            return BUTTON_MANAGER_STATE_TOUCH;
        }
    }

    return BUTTON_MANAGER_STATE_NULL;
}

static uint32_t Button_OnPressed(PoketchButton *button, bool touched, bool tapped) {
    PoketchButton_IncrementTimer(button);

    if (button->screenTouched) {
        uint32_t timer_event = PoketchButton_CheckTimers(button);

        if (timer_event != BUTTON_MANAGER_STATE_NULL) {
            return timer_event;
        }

        if ((button->repeatTime != 0) && (button->timer >= button->repeatTime)) {
            button->timer = 0;
            return BUTTON_MANAGER_STATE_REPEAT;
        }
    } else if (touched) {
        PoketchButton_ChangeState(button, BUTTON_STATE_IDLE);
        return BUTTON_MANAGER_STATE_DRAGGING;
    } else {
        // We don't reset the timer because we want to check for double tap with the same timer
        if (button->doubleTapTime) {
            PoketchButton_ChangeState_NoReset(button, BUTTON_STATE_CHECK_DOUBLE_TAP);
        } else {
            PoketchButton_ChangeState(button, BUTTON_STATE_IDLE);
            return BUTTON_MANAGER_STATE_TAP;
        }
    }

    return BUTTON_MANAGER_STATE_NULL;
}

static uint32_t Button_OnCheckDoubleTap(PoketchButton *button, bool touched, bool tapped) {
    PoketchButton_IncrementTimer(button);

    // Missed the double tap window
    if (button->timer > button->doubleTapTime) {
        PoketchButton_ChangeState(button, BUTTON_STATE_IDLE);
        return BUTTON_MANAGER_STATE_TAP;
    }

    if (button->screenTouched && tapped) {
        PoketchButton_ChangeState(button, BUTTON_STATE_DOUBLE_TAP);
        return BUTTON_MANAGER_STATE_DOUBLE_TAP;
    }

    return BUTTON_MANAGER_STATE_NULL;
}

static uint32_t Button_OnDoubleTap(PoketchButton *button, bool touched, bool tapped) {
    if (button->screenTouched) {
        PoketchButton_IncrementTimer(button);
    } else {
        PoketchButton_ChangeState(button, BUTTON_STATE_IDLE);
    }

    return BUTTON_MANAGER_STATE_NULL;
}

static uint32_t Button_OnReset(PoketchButton *button, bool touched, bool tapped) {
    if (button->screenTouched == false) {
        PoketchButton_ChangeState(button, BUTTON_STATE_IDLE);
    }

    return BUTTON_MANAGER_STATE_NULL;
}
