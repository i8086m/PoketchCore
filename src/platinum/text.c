#include "platinum/text.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/bg_window.h"
#include "platinum/font.h"
#include "platinum/heap.h"
#include "render_text.h"
#include "platinum/string_gf.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"

static enum RenderResult TextPrinter_Render(TextPrinter *printer);

static void Text_DestroyPrinterTask(uint8_t printerID);

static void Text_ZeroPrinterIconGfx(TextPrinter *printer);

static void Text_FreePrinterIconGfx(TextPrinter *printer);

static const FontAttributes *sFontAttributesPtr = nullptr;

static uint8_t sPausePrinter = false;
static SysTask *sTextPrinterTasks[MAX_TEXT_PRINTERS] = {0};
static uint16_t sFontHalfRowLookupTable[4 * 4 * 4 * 4];
static uint16_t sBgColor, sFgColor, sShadowColor;

void Text_SetFontAttributesPtr(const FontAttributes *fontAttributes) {
    sFontAttributesPtr = fontAttributes;
}

static void Text_DestroyPrinterTask(uint8_t printerID) {
    GF_ASSERT(printerID < MAX_TEXT_PRINTERS);
    GF_ASSERT(sTextPrinterTasks[printerID] != nullptr);

    if (printerID < MAX_TEXT_PRINTERS && sTextPrinterTasks[printerID] != nullptr) {
        TextPrinter *printer = SysTask_GetParam(sTextPrinterTasks[printerID]);

        if (printer) {
            Text_FreePrinterIconGfx(printer);
            Heap_Free(printer);
        }

        SysTask_Done(sTextPrinterTasks[printerID]);
        sTextPrinterTasks[printerID] = nullptr;
    }
}

static bool Text_IsPrinterTaskActive(uint8_t printerID) {
    return sTextPrinterTasks[printerID] != nullptr;
}

void Text_ResetAllPrinters() {
    for (int i = 0; i < MAX_TEXT_PRINTERS; i++) {
        sTextPrinterTasks[i] = nullptr;
    }
}

uint8_t Text_IsPrinterActive(uint8_t printerID) {
    return Text_IsPrinterTaskActive(printerID);
}

void Text_RemovePrinter(uint8_t printerID) {
    Text_DestroyPrinterTask(printerID);
}

uint8_t Text_AddPrinterWithParams(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, uint32_t renderDelay, TextPrinterCallback callback) {
    TextPrinterTemplate template;

    template.toPrint.string = string;
    template.window = window;
    template.fontID = fontID;
    template.x = xOffset;
    template.y = yOffset;
    template.currX = xOffset;
    template.currY = yOffset;
    template.letterSpacing = sFontAttributesPtr[fontID].letterSpacing;
    template.lineSpacing = sFontAttributesPtr[fontID].lineSpacing;
    template.dummy14 = sFontAttributesPtr[fontID].dummy;
    template.fgColor = sFontAttributesPtr[fontID].fgColor;
    template.bgColor = sFontAttributesPtr[fontID].bgColor;
    template.shadowColor = sFontAttributesPtr[fontID].shadowColor;
    template.glyphTable = 0;
    template.dummy1A = 0;
    template.cacheColor = 0xFF;

    return Text_AddPrinter(&template, renderDelay, callback);
}

uint8_t Text_AddPrinterWithParamsAndColor(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, uint32_t renderDelay, TextColor color,
                                     TextPrinterCallback callback) {
    TextPrinterTemplate template;

    template.toPrint.string = string;
    template.window = window;
    template.fontID = fontID;
    template.x = xOffset;
    template.y = yOffset;
    template.currX = xOffset;
    template.currY = yOffset;
    template.letterSpacing = sFontAttributesPtr[fontID].letterSpacing;
    template.lineSpacing = sFontAttributesPtr[fontID].lineSpacing;
    template.dummy14 = sFontAttributesPtr[fontID].dummy;
    template.fgColor = GET_TEXT_FG_COLOR(color);
    template.shadowColor = GET_TEXT_SHADOW_COLOR(color);
    template.bgColor = GET_TEXT_BG_COLOR(color);
    template.glyphTable = 0;
    template.dummy1A = 0;
    template.cacheColor = 0xFF;

    return Text_AddPrinter(&template, renderDelay, callback);
}

uint8_t Text_AddPrinterWithParamsColorAndSpacing(Window *window, uint32_t fontID, const String *string, uint32_t xOffset, uint32_t yOffset, uint32_t renderDelay, TextColor color,
                                            uint32_t letterSpacing, uint32_t lineSpacing, TextPrinterCallback callback) {
    TextPrinterTemplate template;

    template.toPrint.string = string;
    template.window = window;
    template.fontID = fontID;
    template.x = xOffset;
    template.y = yOffset;
    template.currX = xOffset;
    template.currY = yOffset;
    template.letterSpacing = letterSpacing;
    template.lineSpacing = lineSpacing;
    template.dummy14 = sFontAttributesPtr[fontID].dummy;
    template.fgColor = GET_TEXT_FG_COLOR(color);
    template.shadowColor = GET_TEXT_SHADOW_COLOR(color);
    template.bgColor = GET_TEXT_BG_COLOR(color);
    template.glyphTable = 0;
    template.dummy1A = 0;
    template.cacheColor = 0xFF;

    return Text_AddPrinter(&template, renderDelay, callback);
}

uint8_t Text_AddPrinter(const TextPrinterTemplate *template, uint32_t renderDelay, TextPrinterCallback callback) {
    if (sFontAttributesPtr == nullptr) {
        return 0xFF;
    }

    TextPrinter *printer = Heap_Alloc(sizeof(TextPrinter));

    printer->active = true;
    printer->callbackResult = 0;

    for (int i = 0; i < 7; i++) {
        printer->substruct[i] = 0;
    }

    printer->template = *template;
    printer->template.toPrint.raw = String_GetData(printer->template.toPrint.string);
    printer->callback = callback;

    sPausePrinter = false;
    Text_ZeroPrinterIconGfx(printer);

    uint32_t i = 0;
    Text_GenerateFontHalfRowLookupTable(template->fgColor, template->bgColor, template->shadowColor);

    while (i < 1024) {
        if (TextPrinter_Render(printer) == RENDER_FINISH) {
            break;
        }

        i++;
    }

    if (renderDelay != TEXT_SPEED_NO_TRANSFER) {
        Window_CopyToVRAM(printer->template.window);
    }

    Text_FreePrinterIconGfx(printer);
    Heap_Free(printer);

    return MAX_TEXT_PRINTERS;
}

static enum RenderResult TextPrinter_Render(TextPrinter *printer) {
    enum RenderResult result;

    do {
        result = Font_RenderText(printer->template.fontID, printer);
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

static void Text_ZeroPrinterIconGfx(TextPrinter *printer) {
    printer->iconGfx = nullptr;
}

static void Text_FreePrinterIconGfx(TextPrinter *printer) {
    if (printer->iconGfx) {
        Heap_Free(printer->iconGfx);
        printer->iconGfx = nullptr;
    }
}
