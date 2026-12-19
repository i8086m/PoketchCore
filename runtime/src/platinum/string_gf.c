#include "string_gf.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"

#include "heap.h"

#define SIZEOF_STRING_HEADER (sizeof(String) - sizeof(charcode_t))
#define STRING_MAGIC_NUMBER  (0xB6F8D2EC)

static void String_Check(const String *string) {
    GF_ASSERT(string != NULL);
    GF_ASSERT(string->integrity == STRING_MAGIC_NUMBER);
}

String *String_Init(u32 size, u32 heapID) {
    String *string = Heap_Alloc(heapID, SIZEOF_STRING_HEADER + (size * sizeof(charcode_t)));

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

void String_FormatInt(String *dst, int num, u32 maxDigits, enum PaddingMode paddingMode, enum CharsetMode charsetMode) {
    static const u32 sPowersOfTen[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    static const charcode_t sDigits_JP[] = {
        CHAR_WIDE_0, CHAR_WIDE_1, CHAR_WIDE_2, CHAR_WIDE_3, CHAR_WIDE_4, CHAR_WIDE_5, CHAR_WIDE_6, CHAR_WIDE_7, CHAR_WIDE_8, CHAR_WIDE_9,
    };
    static const charcode_t sDigits_EN[] = {CHAR_0, CHAR_1, CHAR_2, CHAR_3, CHAR_4, CHAR_5, CHAR_6, CHAR_7, CHAR_8, CHAR_9,};

    String_Check(dst);

    BOOL negative = (num < 0);

    if (dst->maxSize > (maxDigits + negative)) {
        const charcode_t *digitSet = (charsetMode == CHARSET_MODE_JP) ? sDigits_JP : sDigits_EN;

        String_Clear(dst);

        if (negative) {
            num *= -1;
            dst->data[dst->size++] = (charsetMode == CHARSET_MODE_JP) ? CHAR_WIDE_MINUS : CHAR_MINUS;
        }

        u32 div = sPowersOfTen[maxDigits - 1];
        while (div != 0) {
            u16 digit = num / div;
            num -= div * digit;

            if (paddingMode == PADDING_MODE_ZEROES) {
                dst->data[dst->size++] = (digit < 10) ? digitSet[digit] : CHAR_WIDE_QUESTION;
                // If we hit a non-zero digit, flip the padding mode off
            } else if (digit != 0 || div == 1) {
                paddingMode = PADDING_MODE_ZEROES;
                dst->data[dst->size++] = (digit < 10) ? digitSet[digit] : CHAR_WIDE_QUESTION;
            } else if (paddingMode == PADDING_MODE_SPACES) {
                dst->data[dst->size++] = (charsetMode == CHARSET_MODE_JP) ? CHAR_WIDE_SPACE : CHAR_NUM_SPACE;
            }

            div /= 10;
        }

        dst->data[dst->size] = CHAR_EOS;
        return;
    }

    GF_ASSERT(FALSE);
}

u32 String_NumLines(const String *string) {
    String_Check(string);

    int i, count;
    for (i = 0, count = 1; i < string->size; i++) {
        if (string->data[i] == CHAR_CR) {
            count++;
        }
    }

    return count;
}

void String_CopyNumChars(String *dst, const charcode_t *src, u32 num) {
    String_Check(dst);

    if (num <= dst->maxSize) {
        memcpy(dst->data, src, num * sizeof(charcode_t));

        u32 i;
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

    GF_ASSERT(FALSE);
}

const charcode_t *String_GetData(const String *string) {
    String_Check(string);

    return string->data;
}

#define COMPRESSED_MASK (0x01FF)
#define COMPRESSED_EOS  (0x01FF) // 0xFFFF & 0x01FF
