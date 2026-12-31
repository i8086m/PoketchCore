#include "platinum/text.h"


#include "platinum/bg_window.h"
#include "platinum/font.h"
#include "platinum/string_gf.h"

static RenderResult TextPrinter_Render(TextPrinter *printer);

static const FontAttributes *sFontAttributesPtr = nullptr;

static uint16_t sFontHalfRowLookupTable[4 * 4 * 4 * 4];
static uint16_t sBgColor, sFgColor, sShadowColor;

void Text_SetFontAttributesPtr(const FontAttributes *fontAttributes) {
    sFontAttributesPtr = fontAttributes;
}

void Text_AddPrinterWithParams(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset) {
    TextPrinter printer;

    printer.toPrint.string = string;
    printer.window = window;
    printer.fontID = fontID;
    printer.x = xOffset;
    printer.y = yOffset;
    printer.currX = xOffset;
    printer.currY = yOffset;
    printer.letterSpacing = sFontAttributesPtr[fontID].letterSpacing;
    printer.lineSpacing = sFontAttributesPtr[fontID].lineSpacing;
    printer.fgColor = sFontAttributesPtr[fontID].fgColor;
    printer.bgColor = sFontAttributesPtr[fontID].bgColor;
    printer.shadowColor = sFontAttributesPtr[fontID].shadowColor;
    printer.glyphTable = 0;

    Text_AddPrinter(&printer);
}

void Text_AddPrinterWithParamsAndColor(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, TextColor color) {
    TextPrinter printer;

    printer.toPrint.string = string;
    printer.window = window;
    printer.fontID = fontID;
    printer.x = xOffset;
    printer.y = yOffset;
    printer.currX = xOffset;
    printer.currY = yOffset;
    printer.letterSpacing = sFontAttributesPtr[fontID].letterSpacing;
    printer.lineSpacing = sFontAttributesPtr[fontID].lineSpacing;
    printer.fgColor = GET_TEXT_FG_COLOR(color);
    printer.shadowColor = GET_TEXT_SHADOW_COLOR(color);
    printer.bgColor = GET_TEXT_BG_COLOR(color);
    printer.glyphTable = 0;

    Text_AddPrinter(&printer);
}

void Text_AddPrinterWithParamsColorAndSpacing(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, TextColor color,
                                            uint32_t letterSpacing, uint32_t lineSpacing) {
    TextPrinter printer;

    printer.toPrint.string = string;
    printer.window = window;
    printer.fontID = fontID;
    printer.x = xOffset;
    printer.y = yOffset;
    printer.currX = xOffset;
    printer.currY = yOffset;
    printer.letterSpacing = letterSpacing;
    printer.lineSpacing = lineSpacing;
    printer.fgColor = GET_TEXT_FG_COLOR(color);
    printer.shadowColor = GET_TEXT_SHADOW_COLOR(color);
    printer.bgColor = GET_TEXT_BG_COLOR(color);
    printer.glyphTable = 0;

    Text_AddPrinter(&printer);
}

void Text_AddPrinter(TextPrinter *printer) {
    if (sFontAttributesPtr == nullptr) {
        return;
    }

    printer->toPrint.raw = String_GetData(printer->toPrint.string);

    Text_GenerateFontHalfRowLookupTable(printer->fgColor, printer->bgColor, printer->shadowColor);

    for (uint32_t i = 0; i < 1024; i++) {
        if (TextPrinter_Render(printer) == RENDER_FINISH) {
            break;
        }
    }
}

static RenderResult TextPrinter_Render(TextPrinter *printer) {
    RenderResult result;

    do {
        result = Font_RenderText(printer);
    } while (result == RENDER_REPEAT);

    return result;
}

void Text_GenerateFontHalfRowLookupTable(uint8_t fgColor, uint8_t bgColor, uint8_t shadowColor) {
    uint32_t colors[4];

    colors[0] = 0;
    colors[1] = fgColor;
    colors[2] = shadowColor;
    colors[3] = bgColor;

    sBgColor = bgColor;
    sFgColor = fgColor;
    sShadowColor = shadowColor;

    uint32_t idx = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                for (int l = 0; l < 4; l++) {
                    sFontHalfRowLookupTable[idx++] = (colors[l] << 12) | (colors[k] << 8) | (colors[j] << 4) | (colors[i]);
                }
            }
        }
    }
}

void Text_DecompressGlyph(const uint8_t *src, uint8_t *dst) {
    uint16_t *src16 = (uint16_t *) src;
    uint16_t *dst16 = (uint16_t *) dst;

    dst16[0] = sFontHalfRowLookupTable[(uint32_t) src16[0] >> 8];
    dst16[1] = sFontHalfRowLookupTable[(uint32_t) src16[0] & 0xFF];
    dst16[2] = sFontHalfRowLookupTable[(uint32_t) src16[1] >> 8];
    dst16[3] = sFontHalfRowLookupTable[(uint32_t) src16[1] & 0xFF];
    dst16[4] = sFontHalfRowLookupTable[(uint32_t) src16[2] >> 8];
    dst16[5] = sFontHalfRowLookupTable[(uint32_t) src16[2] & 0xFF];
    dst16[6] = sFontHalfRowLookupTable[(uint32_t) src16[3] >> 8];
    dst16[7] = sFontHalfRowLookupTable[(uint32_t) src16[3] & 0xFF];
    dst16[8] = sFontHalfRowLookupTable[(uint32_t) src16[4] >> 8];
    dst16[9] = sFontHalfRowLookupTable[(uint32_t) src16[4] & 0xFF];
    dst16[10] = sFontHalfRowLookupTable[(uint32_t) src16[5] >> 8];
    dst16[11] = sFontHalfRowLookupTable[(uint32_t) src16[5] & 0xFF];
    dst16[12] = sFontHalfRowLookupTable[(uint32_t) src16[6] >> 8];
    dst16[13] = sFontHalfRowLookupTable[(uint32_t) src16[6] & 0xFF];
    dst16[14] = sFontHalfRowLookupTable[(uint32_t) src16[7] >> 8];
    dst16[15] = sFontHalfRowLookupTable[(uint32_t) src16[7] & 0xFF];
}
