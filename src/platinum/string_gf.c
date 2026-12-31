#include "platinum/string_gf.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/enums/charcode.h"

#include "platinum/heap.h"

#define SIZEOF_STRING_HEADER (sizeof(String) - sizeof(charcode_t))
#define STRING_MAGIC_NUMBER  (0xB6F8D2EC)

static void String_Check(const String *string) {
    GF_ASSERT(string != nullptr);
    GF_ASSERT(string->integrity == STRING_MAGIC_NUMBER);
}

String *String_Init(uint32_t size) {
    String *string = Heap_Alloc(SIZEOF_STRING_HEADER + (size * sizeof(charcode_t)));

    if (string) {
        string->integrity = STRING_MAGIC_NUMBER;
        string->maxSize = size;
        string->size = 0;
        string->data[0] = CHAR_EOS;
    }

    return string;
}

void String_Free(String *string) {
    String_Check(string);

    string->integrity = STRING_MAGIC_NUMBER + 1;
    Heap_Free(string);
}

void String_Clear(String *string) {
    String_Check(string);

    string->size = 0;
    string->data[0] = CHAR_EOS;
}

void String_FormatInt(String *dst, int num, uint32_t maxDigits, enum PaddingMode paddingMode) {
    static const uint32_t sPowersOfTen[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    static const charcode_t sDigits_EN[] = {CHAR_0, CHAR_1, CHAR_2, CHAR_3, CHAR_4, CHAR_5, CHAR_6, CHAR_7, CHAR_8, CHAR_9,};

    String_Check(dst);

    bool negative = (num < 0);

    if (dst->maxSize > (maxDigits + negative)) {
        const charcode_t *digitSet = sDigits_EN;

        String_Clear(dst);

        if (negative) {
            num *= -1;
            dst->data[dst->size++] = CHAR_MINUS;
        }

        uint32_t div = sPowersOfTen[maxDigits - 1];
        while (div != 0) {
            uint16_t digit = num / div;
            num -= div * digit;

            if (paddingMode == PADDING_MODE_ZEROES) {
                dst->data[dst->size++] = (digit < 10) ? digitSet[digit] : CHAR_QUESTION;
                // If we hit a non-zero digit, flip the padding mode off
            } else if (digit != 0 || div == 1) {
                paddingMode = PADDING_MODE_ZEROES;
                dst->data[dst->size++] = (digit < 10) ? digitSet[digit] : CHAR_QUESTION;
            } else if (paddingMode == PADDING_MODE_SPACES) {
                dst->data[dst->size++] = CHAR_NUM_SPACE;
            }

            div /= 10;
        }

        dst->data[dst->size] = CHAR_EOS;
        return;
    }

    GF_ASSERT(false);
}

uint32_t String_NumLines(const String *string) {
    String_Check(string);

    int i, count;
    for (i = 0, count = 1; i < string->size; i++) {
        if (string->data[i] == CHAR_CR) {
            count++;
        }
    }

    return count;
}

void String_CopyNumChars(String *dst, const charcode_t *src, uint32_t num) {
    String_Check(dst);

    if (num <= dst->maxSize) {
        memcpy(dst->data, src, num * sizeof(charcode_t));

        uint32_t i;
        for (i = 0; i < num; i++) {
            if (dst->data[i] == CHAR_EOS) {
                break;
            }
        }

        dst->size = i;
        if (i == num) {
            dst->data[num - 1] = CHAR_EOS;
        }

        return;
    }

    GF_ASSERT(false);
}

const charcode_t *String_GetData(const String *string) {
    String_Check(string);

    return string->data;
}
