#pragma once


#include "render_text.h"
#include "platinum/string_gf.h"

#define MAX_LETTER_HEIGHT       16
#define MAX_LETTER_HEIGHT_TILES ((MAX_LETTER_HEIGHT + 7) / 8)

#define TEXT_LINES(n)                             ((n) * MAX_LETTER_HEIGHT)
#define TEXT_LINES_TILES(n)                       ((n) * MAX_LETTER_HEIGHT_TILES)
#define TEXT_LINES_WITH_SPACING(n, spacing)       ((n) * MAX_LETTER_HEIGHT + ((n) - 1) * spacing)
#define TEXT_LINES_WITH_SPACING_TILES(n, spacing) ((n) * MAX_LETTER_HEIGHT_TILES + ((n) - 1) * spacing)

enum Font {
    FONT_SYSTEM = 0,
    FONT_MESSAGE,
    FONT_SUBSCREEN,
    FONT_UNOWN,

    FONT_MAX,
};

enum FontAttribute {
    FONTATTR_MAX_LETTER_WIDTH = 0,
    FONTATTR_MAX_LETTER_HEIGHT,
    FONTATTR_LETTER_SPACING,
    FONTATTR_LINE_SPACING,
    FONTATTR_DUMMY,
    FONTATTR_FG_COLOR,
    FONTATTR_BG_COLOR,
    FONTATTR_SHADOW_COLOR,
};

typedef struct FontAttributes {
    uint8_t maxLetterWidth;
    uint8_t maxLetterHeight;
    uint8_t letterSpacing;
    uint8_t lineSpacing;
    uint8_t dummy;
    uint8_t fgColor;
    uint8_t bgColor;
    uint8_t shadowColor;
} FontAttributes;

void Fonts_Init();

void Font_InitManager(enum Font font);

const TextGlyph *Font_TryLoadGlyph(enum Font font, charcode_t c);

enum RenderResult Font_RenderText(enum Font font, TextPrinter *printer);

uint32_t Font_CalcStringWidth(enum Font font, const String *string, uint32_t letterSpacing);

uint8_t Font_GetAttribute(uint8_t font, uint8_t attribute);

uint32_t Font_CalcMaxLineWidth(enum Font font, const String *string, uint32_t letterSpacing);
