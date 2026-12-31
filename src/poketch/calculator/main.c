#include "nitro/nitro.h"

#include "poketch/calculator/graphics.h"
#include "poketch/calculator/value.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/pokemon.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchCalculator {
    uint8_t state;
    uint8_t subState;
    uint8_t nextState;
    uint8_t shouldExit;
    uint8_t decimalActive;
    uint8_t unused;
    uint16_t pressedButton;
    enum CalculatorGraphicsTask nextGraphicsTask;
    PoketchButtonManager *buttonManager;
    PoketchSystem *poketchSys;
    CalculatorGraphics *graphics;
    CalculatorData calcData;
} PoketchCalculator;

typedef bool (*StateFunc)(PoketchCalculator *);

enum CalculatorState {
    STATE_LOAD_APP = 0,
    STATE_ENTER_OPERAND_1,
    STATE_ENTER_OPERATOR,
    STATE_ENTER_OPERAND_2,
    STATE_SHOW_RESULT,
    STATE_VALUE_ERROR,
    STATE_SHUTDOWN,
};

void Calculator_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchCalculator *appData, uint32_t appID, BgConfig *bgConfig);

static void Free(PoketchCalculator *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchCalculator *appData, enum CalculatorState newState);

static bool State_LoadApp(PoketchCalculator *appData);

static bool State_EnterOperand1(PoketchCalculator *appData);

static bool State_EnterOperator(PoketchCalculator *appData);

static bool State_EnterOperand2(PoketchCalculator *appData);

static bool State_ShowResult(PoketchCalculator *appData);

static bool State_ShowValueError(PoketchCalculator *appData);

static bool State_UnloadApp(PoketchCalculator *appData);

static void ResetCalculatorState(PoketchCalculator *appData);

static bool EvaluateResult(PoketchCalculator *appData, uint32_t operator);

static void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result);

void Calculator_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchCalculator *calculator = Heap_Alloc(sizeof(PoketchCalculator));

    if (calculator != nullptr) {
        if (Init(calculator, appID, bgConfig)) {
            calculator->poketchSys = poketchSys;
            SysTask_Start(Task_Main, calculator, 1);
            *appData = calculator;

            return true;
        }
    }
    return false;
}

static bool Init(PoketchCalculator *appData, uint32_t appID, BgConfig *bgConfig) {
    static const TouchScreenRect sButtonHitboxes[] = {
        {.rect = {.top = 144, .bottom = 175, .left = 32, .right = 95}}, // 0
        {.rect = {.top = 112, .bottom = 143, .left = 32, .right = 63}}, // 1
        {.rect = {.top = 112, .bottom = 143, .left = 64, .right = 95}}, // 2
        {.rect = {.top = 112, .bottom = 143, .left = 96, .right = 127}}, // 3
        {.rect = {.top = 80, .bottom = 111, .left = 32, .right = 63}}, // 4
        {.rect = {.top = 80, .bottom = 111, .left = 64, .right = 95}}, // 5
        {.rect = {.top = 80, .bottom = 111, .left = 96, .right = 127}}, // 6
        {.rect = {.top = 48, .bottom = 79, .left = 32, .right = 63}}, // 7
        {.rect = {.top = 48, .bottom = 79, .left = 64, .right = 95}}, // 8
        {.rect = {.top = 48, .bottom = 79, .left = 96, .right = 127}}, // 9
        {.rect = {.top = 144, .bottom = 175, .left = 96, .right = 127}}, // decimal point
        {.rect = {.top = 80, .bottom = 111, .left = 160, .right = 191}}, // minus
        {.rect = {.top = 80, .bottom = 111, .left = 128, .right = 159}}, // plus
        {.rect = {.top = 112, .bottom = 143, .left = 128, .right = 159}}, // times
        {.rect = {.top = 112, .bottom = 143, .left = 160, .right = 191}}, // divide
        {.rect = {.top = 144, .bottom = 175, .left = 128, .right = 191}}, // equals
        {.rect = {.top = 48, .bottom = 79, .left = 128, .right = 191}}, // clear
    };


    if (PoketchCalculatorGraphics_New(&appData->graphics, &appData->calcData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->nextState = 0;
        appData->decimalActive = false;
        appData->pressedButton = CALC_BUTTON_NULL;
        appData->nextGraphicsTask = -1;

        CalculatorValue_New(&appData->calcData.operand1, CALCULATOR_MAX_DIGITS);
        CalculatorValue_New(&appData->calcData.operand2, CALCULATOR_MAX_DIGITS);
        CalculatorValue_New(&appData->calcData.result, CALCULATOR_MAX_DIGITS);

        if ((appData->calcData.operand1 == nullptr) || (appData->calcData.operand2 == nullptr) || (appData->calcData.result == nullptr)) {
            return false;
        }

        appData->buttonManager = PoketchButtonManager_New(sButtonHitboxes, NUM_BUTTONS, ButtonCallback, appData);

        if (appData->buttonManager == nullptr) {
            return false;
        }
    }

    return true;
}

static void Free(PoketchCalculator *appData) {
    if (appData->calcData.operand1) {
        CalculatorValue_Free(appData->calcData.operand1);
    }

    if (appData->calcData.operand2) {
        CalculatorValue_Free(appData->calcData.operand2);
    }

    if (appData->calcData.result) {
        CalculatorValue_Free(appData->calcData.result);
    }

    if (appData->buttonManager) {
        PoketchButtonManager_Free(appData->buttonManager);
    }

    PoketchCalculatorGraphics_Free(appData->graphics);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EnterOperand1,
        State_EnterOperator,
        State_EnterOperand2,
        State_ShowResult,
        State_ShowValueError,
        State_UnloadApp
    };

    PoketchCalculator *calculator = appData;

    if (calculator->shouldExit) {
        ChangeState(calculator, STATE_SHUTDOWN);
        calculator->shouldExit = false;
    }

    if (calculator->state < NELEMS(stateFuncs)) {
        calculator->pressedButton = CALC_BUTTON_NULL;
        PoketechSystem_UpdateButtonManager(calculator->poketchSys, calculator->buttonManager);

        if (stateFuncs[calculator->state](calculator)) {
            PoketchSystem *ps = calculator->poketchSys;
            Free(calculator);
            Heap_Free(calculator);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchCalculator *) appData)->shouldExit = true;
}

static void ChangeState(PoketchCalculator *appData, enum CalculatorState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->nextState = appData->state;
    appData->subState = 0;
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchCalculator *calculator = appData;

    switch (touchState) {
        case BUTTON_TOUCH_RELEASED:
            calculator->calcData.pressedButton = buttonID;
            PoketchCalculatorGraphics_StartTask(calculator->graphics, CALCULATOR_GRAPHICS_RELEASE_BUTTON);
            break;
        case BUTTON_TOUCH_PRESSED:
            calculator->calcData.pressedButton = buttonID;
            PoketchCalculatorGraphics_StartTask(calculator->graphics, CALCULATOR_GRAPHICS_PRESS_BUTTON);
            break;
    }

    if (buttonState == BUTTON_MANAGER_STATE_TAP) {
        calculator->pressedButton = buttonID;
    }
}

static bool State_LoadApp(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCalculatorGraphics_StartTask(appData->graphics, CALCULATOR_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, CALCULATOR_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_ENTER_OPERAND_1);
            }
            break;
    }

    return false;
}

static bool State_EnterOperand1(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            appData->nextGraphicsTask = -1;

            switch (appData->pressedButton) {
                case CALC_BUTTON_NULL:
                    break;
                case CALC_BUTTON_CLEAR:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
                    break;
                case CALC_BUTTON_DECIMAL:
                    appData->decimalActive = true;
                    break;
                case CALC_BUTTON_PLUS:
                case CALC_BUTTON_MINUS:
                case CALC_BUTTON_DIVIDE:
                case CALC_BUTTON_TIMES:
                    appData->calcData.pendingOperation = appData->pressedButton;
                    appData->decimalActive = false;
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
                    appData->nextState = STATE_ENTER_OPERATOR;
                    break;
                case CALC_BUTTON_EQUALS:
                    PlayResultSpeciesCry(appData, appData->calcData.operand1);
                    CalculatorValue_Clear(appData->calcData.operand1);
                    break;
                default:
                    if (appData->decimalActive) {
                        if (CalculatorValue_AppendDecimalDigit(appData->calcData.operand1, appData->pressedButton)) {
                            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                        }
                    } else {
                        if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                        }
                    }
            }

            if (appData->nextGraphicsTask != -1) {
                PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
                appData->subState++;
            } else if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            }
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
                if (appData->nextState != appData->state) {
                    ChangeState(appData, appData->nextState);
                } else {
                    appData->subState = 0;
                }
            }
            break;
    }

    return false;
}

static bool State_EnterOperator(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            appData->nextGraphicsTask = -1;

            switch (appData->pressedButton) {
                case CALC_BUTTON_NULL:
                    break;
                case CALC_BUTTON_CLEAR:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_DECIMAL:
                    CalculatorValue_Clear(appData->calcData.operand2);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                    appData->decimalActive = true;
                    appData->nextState = STATE_ENTER_OPERAND_2;
                    break;
                case CALC_BUTTON_PLUS:
                case CALC_BUTTON_MINUS:
                case CALC_BUTTON_DIVIDE:
                case CALC_BUTTON_TIMES:
                    appData->calcData.pendingOperation = appData->pressedButton;
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
                    break;
                case CALC_BUTTON_EQUALS:
                    CalculatorValue_CopyPointer(appData->calcData.operand2, appData->calcData.operand1);

                    if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                        PlayResultSpeciesCry(appData, appData->calcData.result);
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                        appData->nextState = STATE_SHOW_RESULT;
                    } else {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                        appData->nextState = STATE_VALUE_ERROR;
                    }
                    break;
                default:
                    CalculatorValue_Clear(appData->calcData.operand2);

                    if (CalculatorValue_AppendDigit(appData->calcData.operand2, appData->pressedButton)) {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                        appData->nextState = STATE_ENTER_OPERAND_2;
                    }
                    break;
            }

            if (appData->nextGraphicsTask != -1) {
                PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
                appData->subState++;
            } else if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            }
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
                if (appData->nextState != appData->state) {
                    ChangeState(appData, appData->nextState);
                } else {
                    appData->subState = 0;
                }
            }
            break;
    }

    return false;
}

static bool State_EnterOperand2(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            appData->nextGraphicsTask = -1;

            switch (appData->pressedButton) {
                case CALC_BUTTON_NULL:
                    break;
                case CALC_BUTTON_CLEAR:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_DECIMAL:
                    appData->decimalActive = true;
                    break;
                case CALC_BUTTON_PLUS:
                case CALC_BUTTON_MINUS:
                case CALC_BUTTON_DIVIDE:
                case CALC_BUTTON_TIMES:
                    if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                        appData->calcData.pendingOperation = appData->pressedButton;
                        appData->decimalActive = false;
                        CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT_AND_OP;
                        appData->nextState = STATE_ENTER_OPERATOR;
                    } else {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                        appData->nextState = STATE_VALUE_ERROR;
                    }
                    break;
                case CALC_BUTTON_EQUALS:
                    if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                        PlayResultSpeciesCry(appData, appData->calcData.result);
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                        appData->decimalActive = false;
                        appData->nextState = STATE_SHOW_RESULT;
                    } else {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                        appData->nextState = STATE_VALUE_ERROR;
                    }
                    break;
                default:
                    if (appData->decimalActive) {
                        if (CalculatorValue_AppendDecimalDigit(appData->calcData.operand2, appData->pressedButton)) {
                            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                        }
                    } else {
                        if (CalculatorValue_AppendDigit(appData->calcData.operand2, appData->pressedButton)) {
                            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                        }
                    }
                    break;
            }

            if (appData->nextGraphicsTask != -1) {
                PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
                appData->subState++;
            } else if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            }
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
                if (appData->nextState != appData->state) {
                    ChangeState(appData, appData->nextState);
                } else {
                    appData->subState = 0;
                }
            }
            break;
    }

    return false;
}

static bool State_ShowResult(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            appData->nextGraphicsTask = -1;

            switch (appData->pressedButton) {
                case CALC_BUTTON_NULL:
                    break;
                case CALC_BUTTON_CLEAR:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_DECIMAL:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                    appData->decimalActive = true;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_PLUS:
                case CALC_BUTTON_MINUS:
                case CALC_BUTTON_DIVIDE:
                case CALC_BUTTON_TIMES:
                    appData->calcData.pendingOperation = appData->pressedButton;
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
                    appData->decimalActive = false;
                    CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);
                    appData->nextState = STATE_ENTER_OPERATOR;
                    break;
                case CALC_BUTTON_EQUALS:
                    CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);

                    if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                        PlayResultSpeciesCry(appData, appData->calcData.result);
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                        appData->decimalActive = false;
                    } else {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                        appData->nextState = STATE_VALUE_ERROR;
                    }
                    break;
                default:
                    CalculatorValue_Clear(appData->calcData.operand1);

                    if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                    }

                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
            }

            if (appData->nextGraphicsTask != -1) {
                PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
                appData->subState++;
            } else if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            }
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
                if (appData->nextState != appData->state) {
                    ChangeState(appData, appData->nextState);
                } else {
                    appData->subState = 0;
                }
            }
            break;
    }

    return false;
}

static bool State_ShowValueError(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            appData->nextGraphicsTask = -1;

            switch (appData->pressedButton) {
                case CALC_BUTTON_NULL:
                    break;
                case CALC_BUTTON_CLEAR:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_DECIMAL:
                    ResetCalculatorState(appData);
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                    appData->decimalActive = true;
                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
                case CALC_BUTTON_PLUS:
                case CALC_BUTTON_MINUS:
                case CALC_BUTTON_DIVIDE:
                case CALC_BUTTON_TIMES:
                case CALC_BUTTON_EQUALS:
                    break;
                default:
                    ResetCalculatorState(appData);

                    if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                        appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                    }

                    appData->nextState = STATE_ENTER_OPERAND_1;
                    break;
            }

            if (appData->nextGraphicsTask != -1) {
                PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
                appData->subState++;
            } else if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            }
            break;
        case 1:
            if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
                if (appData->nextState != appData->state) {
                    ChangeState(appData, appData->nextState);
                } else {
                    appData->subState = 0;
                }
            }
            break;
    }

    return false;
}

static void ResetCalculatorState(PoketchCalculator *appData) {
    CalculatorValue_Clear(appData->calcData.operand1);
    CalculatorValue_Clear(appData->calcData.operand2);
    CalculatorValue_Clear(appData->calcData.result);

    appData->calcData.pendingOperation = CALC_BUTTON_NULL;
    appData->decimalActive = false;
}

static bool EvaluateResult(PoketchCalculator *appData, uint32_t operator) {
    switch (operator) {
        case CALC_BUTTON_PLUS:
            CalculatorValue_Add(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
            break;
        case CALC_BUTTON_MINUS:
            CalculatorValue_Subtract(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
            break;
        case CALC_BUTTON_TIMES:
            CalculatorValue_Multiply(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
            break;
        case CALC_BUTTON_DIVIDE:
            CalculatorValue_Divide(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
            break;
    }

    return CalculatorValue_CanBeDisplayed(appData->calcData.result, CALCULATOR_MAX_DIGITS);
}

static bool State_UnloadApp(PoketchCalculator *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCalculatorGraphics_StartTask(appData->graphics, CALCULATOR_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchCalculatorGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result) {
    int64_t lookupValue = CalculatorValue_GetSignedInt(result);

    if (lookupValue > 0 && lookupValue <= NATIONAL_DEX_COUNT) {
        // Works like that in-game if national dex in obtained
        // Otherwise it will use shinnou dex numbers, which require a lookup table
        uint16_t species = lookupValue;

        // In-game also checks for Pokedex_HasSeenSpecies()
        if (species > 0 && species <= NATIONAL_DEX_COUNT) {
            PoketchSystem_PlayCry(species, 0);
        }
    }
}
