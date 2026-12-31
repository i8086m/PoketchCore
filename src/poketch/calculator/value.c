#include "poketch/calculator/value.h"


#include "platinum/heap.h"
#include "nitro/vec_math.h"

static const uint64_t powersOfTen[] = {
    1,
    10,
    100,
    1000,
    10000,
    100000,
    1000000,
    10000000,
    100000000,
    1000000000,
    10000000000
};

static uint32_t GetLengthLeftOfDecimal(const CalculatorValue *value);

static uint32_t GetLength(const CalculatorValue *value);

static void Simplify(CalculatorValue *value);

static void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2);

static bool IsEqual(const CalculatorValue *value1, const CalculatorValue *value2);

bool CalculatorValue_New(CalculatorValue **dest, uint32_t maxDigits) {
    *dest = Heap_Alloc(sizeof(CalculatorValue));

    if (*dest) {
        (*dest)->maxDigits = maxDigits;
        CalculatorValue_Clear(*dest);
        return true;
    }

    return false;
}

void CalculatorValue_Free(CalculatorValue *value) {
    Heap_Free(value);
}

void CalculatorValue_Clear(CalculatorValue *value) {
    value->significand = 0;
    value->isNegative = false;
    value->decimalPlaces = 0;
    value->invalid = false;
}

void CalculatorValue_CopyPointer(CalculatorValue *dest, const CalculatorValue *src) {
    *dest = *src;
}

void CalculatorValue_Add(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result) {
    if ((value1->isNegative == false) && (value2->isNegative == true)) {
        CalculatorValue negatedValue = *value2;

        negatedValue.isNegative = false;
        CalculatorValue_Subtract(value1, &negatedValue, result);
        return;
    }

    if ((value1->isNegative == true) && (value2->isNegative == false)) {
        CalculatorValue negatedValue = *value1;

        negatedValue.isNegative = false;
        CalculatorValue_Subtract(value2, &negatedValue, result);
        return;
    }

    CalculatorValue aligned1, aligned2;

    AlignDecimalPoints(value1, value2, &aligned1, &aligned2);

    result->significand = aligned1.significand + aligned2.significand;
    result->decimalPlaces = aligned1.decimalPlaces;
    result->isNegative = aligned1.isNegative;

    Simplify(result);
}

void CalculatorValue_Subtract(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result) {
    if (((value1->isNegative == false) && (value2->isNegative == true)) || ((value1->isNegative == true) && (value2->isNegative == false))) {
        CalculatorValue negatedValue = *value2;

        negatedValue.isNegative ^= 1;
        CalculatorValue_Add(value1, &negatedValue, result);
        return;
    }

    if (IsEqual(value1, value2)) {
        CalculatorValue_Clear(result);
        return;
    }

    CalculatorValue temp1, temp2;

    AlignDecimalPoints(value1, value2, &temp1, &temp2);

    value1 = &temp1;
    value2 = &temp2;

    if ((value1->significand < value2->significand) ^ value1->isNegative) {
        const CalculatorValue *swap = value1;
        value1 = value2;
        value2 = swap;
        result->isNegative = value1->isNegative ^ 1;
    } else {
        result->isNegative = value1->isNegative;
    }

    result->significand = value1->significand - value2->significand;
    result->decimalPlaces = value1->decimalPlaces;

    Simplify(result);
}

void CalculatorValue_Multiply(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result) {
    result->significand = value1->significand * value2->significand;
    result->decimalPlaces = value1->decimalPlaces + value2->decimalPlaces;
    result->isNegative = value1->isNegative ^ value2->isNegative;

    Simplify(result);
}

void CalculatorValue_Divide(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result) {
    CalculatorValue dividend, divisor;
    uint64_t remainder;
    uint32_t resultLength;

    if (value2->significand == 0) {
        result->invalid = true;
        return;
    }

    AlignDecimalPoints(value1, value2, &dividend, &divisor);
    value1 = &dividend;
    value2 = &divisor;

    const uint64_t numer1 = dividend.significand;
    const uint64_t denom1 = divisor.significand;

    result->significand = (numer1 / denom1);
    result->decimalPlaces = 0;

    resultLength = GetLengthLeftOfDecimal(result);

    remainder = (numer1 % denom1);
    while (remainder) {
        if (resultLength + 1 + result->decimalPlaces >= result->maxDigits) {
            break;
        }

        remainder *= 10;

        const uint64_t numer2 = remainder;
        const uint64_t denom2 = divisor.significand;

        result->significand *= 10;
        result->significand += (numer2 / denom2);
        result->decimalPlaces++;

        remainder = (numer2 % denom2);
    }

    result->isNegative = value1->isNegative ^ value2->isNegative;
}

bool CalculatorValue_AppendDigit(CalculatorValue *value, uint32_t newDigit) {
    if (GetLength(value) >= value->maxDigits) {
        return false;
    }

    if (value->decimalPlaces == 0) {
        value->significand *= 10;
        value->significand += newDigit;
    }

    return true;
}

bool CalculatorValue_AppendDecimalDigit(CalculatorValue *value, uint32_t newDigit) {
    if (GetLength(value) >= value->maxDigits) {
        return false;
    }

    value->significand *= 10;
    value->significand += newDigit;
    value->decimalPlaces++;

    return true;
}

static bool IsEqual(const CalculatorValue *value, const CalculatorValue *value2) {
    if (value->significand != value2->significand) {
        return false;
    }

    if (value->decimalPlaces != value2->decimalPlaces) {
        return false;
    }

    if (value->isNegative != value2->isNegative) {
        if (value->significand != 0) {
            return false;
        }
    }

    return true;
}

bool CalculatorValue_CanBeDisplayed(const CalculatorValue *value, uint32_t maxDigits) {
    uint32_t length;

    if (value->invalid) {
        return false;
    }

    length = GetLengthLeftOfDecimal(value);

    if (value->decimalPlaces) {
        length += 1 + value->decimalPlaces;
    }

    if (length > maxDigits) {
        return false;
    }

    return true;
}

bool CalculatorValue_GetDisplaySymbols(const CalculatorValue *value, uint16_t *displaySymbols) {
    uint64_t significand;
    uint32_t numDigits, totalSymbols;
    int32_t numLeadingZeros;
    uint16_t *displayIdx;

    if (value->invalid) {
        return false;
    }

    if (value->significand == 0) {
        *displaySymbols++ = 0;

        if (value->decimalPlaces) {
            *displaySymbols++ = DISPLAY_SYMBOL_DECIMAL;

            for (numLeadingZeros = 0; numLeadingZeros < value->decimalPlaces; numLeadingZeros++) {
                *displaySymbols++ = 0;
            }
        }

        *displaySymbols = DISPLAY_SYMBOL_TERMINATE;
        return true;
    }

    significand = value->significand;
    numDigits = 1;

    while (significand >= powersOfTen[numDigits]) {
        numDigits++;
    }

    totalSymbols = numDigits;
    numLeadingZeros = value->decimalPlaces - numDigits;

    if (numLeadingZeros >= 0) {
        totalSymbols += 2 + numLeadingZeros;
    } else if (value->decimalPlaces) {
        totalSymbols += 1;
    }

    if (totalSymbols + value->isNegative > value->maxDigits) {
        return false;
    }

    if (value->isNegative == 1) {
        *displaySymbols++ = DISPLAY_SYMBOL_NEGATIVE;
    }

    displayIdx = displaySymbols;

    if (numLeadingZeros >= 0) {
        *displayIdx++ = 0;
        *displayIdx++ = 10;

        while (numLeadingZeros--) {
            *displayIdx++ = 0;
        }
    } else {
        int32_t integerDigits = numLeadingZeros * -1;

        for (numLeadingZeros = 0; numLeadingZeros < integerDigits; numLeadingZeros++) {
            const uint64_t numer3 = significand;
            const uint64_t denom3 = powersOfTen[numDigits - 1 - numLeadingZeros];
            *displayIdx++ = 0 + (numer3 / denom3);
            significand = (numer3 % denom3);
        }

        if (value->decimalPlaces) {
            *displayIdx++ = DISPLAY_SYMBOL_DECIMAL;
        }
    }

    if ((displayIdx - displaySymbols) < totalSymbols) {
        int32_t fractionalDigits = totalSymbols - (displayIdx - displaySymbols);

        for (numLeadingZeros = 0; numLeadingZeros < fractionalDigits; numLeadingZeros++) {
            const uint64_t numer4 = significand;
            const uint64_t denom4 = powersOfTen[fractionalDigits - 1 - numLeadingZeros];
            *displayIdx++ = 0 + (numer4 / denom4);
            significand = (numer4 % denom4);
        }
    }

    *displayIdx = DISPLAY_SYMBOL_TERMINATE;

    return true;
}

int64_t CalculatorValue_GetSignedInt(const CalculatorValue *value) {
    int64_t integer = value->significand;

    integer /= powersOfTen[value->decimalPlaces];

    if (value->isNegative == 1) {
        integer *= -1;
    }

    return integer;
}

static uint32_t GetLengthLeftOfDecimal(const CalculatorValue *value) {
    uint64_t powerOfTen = 10;
    uint32_t length = 1;

    while (value->significand >= powerOfTen) {
        if (++length > value->maxDigits) {
            break;
        }

        powerOfTen *= 10;
    }

    if (length > value->decimalPlaces) {
        length -= value->decimalPlaces;
    } else {
        length = 1;
    }

    length += value->isNegative;

    return length;
}

static uint32_t GetLength(const CalculatorValue *value) {
    uint32_t length = GetLengthLeftOfDecimal(value);

    if (value->decimalPlaces) {
        length += (1 + value->decimalPlaces);
    }

    return length;
}

static void Simplify(CalculatorValue *value) {
    uint32_t length;

    // Remove trailing zeroes after decimal point
    if (value->decimalPlaces) {
        while (value->significand % 10 == 0) {
            value->significand /= 10;
            if (--value->decimalPlaces == 0) {
                break;
            }
        }
    }

    length = GetLengthLeftOfDecimal(value);

    // Truncate value to fit on screen
    if (value->decimalPlaces) {
        length += 1 + value->decimalPlaces;

        if (length > value->maxDigits) {
            uint32_t extraLength = length - value->maxDigits;

            if (extraLength <= value->decimalPlaces) {
                value->significand = (value->significand / powersOfTen[extraLength]);
                value->decimalPlaces -= extraLength;
            }
        }
    }
}

static void AlignDecimalPoints(const CalculatorValue *value1, const CalculatorValue *value2, CalculatorValue *result1, CalculatorValue *result2) {
    *result1 = *value1;
    *result2 = *value2;

    if (result1->decimalPlaces < result2->decimalPlaces) {
        CalculatorValue *swap = result1;
        result1 = result2;
        result2 = swap;
    }

    uint32_t padding = result1->decimalPlaces - result2->decimalPlaces;

    result2->significand *= powersOfTen[padding];
    result2->decimalPlaces = result1->decimalPlaces;
}
