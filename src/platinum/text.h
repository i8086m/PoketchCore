#pragma once

#include "platinum/bg_window.h"
#include "platinum/font.h"
#include "platinum/string_gf.h"

typedef uint32_t TextColor;

#define TEXT_COLOR_MASK         0xFF
#define TEXT_COLOR_FG_SHIFT     16
#define TEXT_COLOR_SHADOW_SHIFT 8
#define TEXT_COLOR_BG_SHIFT     0

#define TEXT_COLOR(letter, shadow, bg) ((TextColor)(((letter & TEXT_COLOR_MASK) << TEXT_COLOR_FG_SHIFT) \
    | ((shadow & TEXT_COLOR_MASK) << TEXT_COLOR_SHADOW_SHIFT)                                           \
    | ((bg & TEXT_COLOR_MASK) << TEXT_COLOR_BG_SHIFT)))
#define GET_TEXT_FG_COLOR(color)     (((color) >> TEXT_COLOR_FG_SHIFT) & TEXT_COLOR_MASK)
#define GET_TEXT_SHADOW_COLOR(color) (((color) >> TEXT_COLOR_SHADOW_SHIFT) & TEXT_COLOR_MASK)
#define GET_TEXT_BG_COLOR(color)     (((color) >> TEXT_COLOR_BG_SHIFT) & TEXT_COLOR_MASK)


enum TextAlignment {
    TEXT_ALIGN_LEFT,
    TEXT_ALIGN_CENTER,
    TEXT_ALIGN_RIGHT
};

void Text_SetFontAttributesPtr(const FontAttributes *fontAttributes);

void Text_AddPrinterWithParams(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset);

void Text_AddPrinterWithParamsAndColor(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, TextColor color);

void Text_AddPrinterWithParamsColorAndSpacing(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, TextColor color,
                                            uint32_t letterSpacing, uint32_t lineSpacing);

void Text_AddPrinter(TextPrinter *printer);

void Text_GenerateFontHalfRowLookupTable(uint8_t fgColor, uint8_t bgColor, uint8_t shadowColor);

void Text_DecompressGlyph(const uint8_t *src, uint8_t *dst);
