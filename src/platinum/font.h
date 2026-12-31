#pragma once


#include "bg_window.h"
#include "platinum/string_gf.h"

#define MAX_LETTER_HEIGHT       16
#define MAX_LETTER_HEIGHT_TILES ((MAX_LETTER_HEIGHT + 7) / 8)

#define TEXT_LINES(n)                             ((n) * MAX_LETTER_HEIGHT)
#define TEXT_LINES_TILES(n)                       ((n) * MAX_LETTER_HEIGHT_TILES)
#define TEXT_LINES_WITH_SPACING(n, spacing)       ((n) * MAX_LETTER_HEIGHT + ((n) - 1) * spacing)
#define TEXT_LINES_WITH_SPACING_TILES(n, spacing) ((n) * MAX_LETTER_HEIGHT_TILES + ((n) - 1) * spacing)

typedef struct TextGlyph {
    uint8_t gfx[128];
    uint8_t width;
    uint8_t height;
} TextGlyph;


union StringToPrint {
    const charcode_t *raw;
    const String *string;
};

typedef struct TextPrinter {
    union StringToPrint toPrint;
    Window *window;
    uint8_t fontID;
    uint8_t x;
    uint8_t y;
    uint16_t currX;
    uint16_t currY;
    uint16_t letterSpacing;
    uint16_t lineSpacing;
    uint8_t fgColor;
    uint8_t bgColor;
    uint8_t shadowColor;
    uint16_t glyphTable;
} TextPrinter;

typedef enum RenderResult {
    RENDER_PRINT,
    RENDER_FINISH,
    RENDER_REPEAT, // Run render function again, if e.g. a control code is encountered.
} RenderResult;

enum Font {
    FONT_SYSTEM = 0,
    FONT_SUBSCREEN,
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

RenderResult Font_RenderText(TextPrinter *printer);

uint32_t Font_CalcStringWidth(enum Font font, const String *string, uint32_t letterSpacing);

uint8_t Font_GetAttribute(uint8_t font, uint8_t attribute);

uint32_t Font_CalcMaxLineWidth(enum Font font, const String *string, uint32_t letterSpacing);
