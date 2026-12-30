#ifndef POKEPLATINUM_POKETCH_CALCULATOR_VALUE_H
#define POKEPLATINUM_POKETCH_CALCULATOR_VALUE_H

#define CALCULATOR_MAX_DIGITS 10

#define DISPLAY_SYMBOL_DECIMAL   10
#define DISPLAY_SYMBOL_NEGATIVE  11
#define DISPLAY_SYMBOL_INVALID   12
#define DISPLAY_SYMBOL_TERMINATE 13

typedef struct CalculatorValue {
    uint64_t significand;
    uint8_t decimalPlaces;
    uint8_t isNegative;
    uint8_t maxDigits;
    uint8_t invalid;
} CalculatorValue;

bool CalculatorValue_New(CalculatorValue **dest, uint32_t maxDigits);

void CalculatorValue_Free(CalculatorValue *value);

void CalculatorValue_Clear(CalculatorValue *value);

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src);

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result);

bool CalculatorValue_AppendDigit(CalculatorValue *value, uint32_t newDigit);

bool CalculatorValue_AppendDecimalDigit(CalculatorValue *value, uint32_t newDigit);

bool CalculatorValue_CanBeDisplayed(const CalculatorValue *value, uint32_t maxDigits);

bool CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, uint16_t *displaySymbols);

int64_t CalculatorValue_GetSignedInt(const CalculatorValue *value);

#endif // POKEPLATINUM_POKETCH_CALCULATOR_VALUE_H
