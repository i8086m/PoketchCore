#include "render_text.h"

#include <nitro.h>
#include <stdio.h>

#include "constants/charcode.h"

#include "bg_window.h"
#include "charcode.h"
#include "font.h"
#include "text.h"


enum RenderResult RenderText(TextPrinter *printer) {
    TextPrinterSubstruct *substruct = (TextPrinterSubstruct *) printer->substruct;
    charcode_t currChar;

    currChar = *printer->template.toPrint.raw;
    printer->template.toPrint.raw++;

    GF_ASSERT(currChar != CHAR_COMPRESSED_MARK);

    switch (currChar) {
        case CHAR_EOS:
            return RENDER_FINISH;

        case CHAR_CR:
            printer->template.currX = printer->template.x;
            printer->template.currY += Font_GetAttribute(printer->template.fontID, 1) + printer->template.lineSpacing;
            return RENDER_REPEAT;

        case CHAR_PLACEHOLDER_BEGIN:
            printer->template.toPrint.raw++;
            return RENDER_REPEAT;

        case CHAR_FORMAT_ARG:
            printer->template.toPrint.raw--;
            currChar = CharCode_FormatArgType(printer->template.toPrint.raw);

            switch (currChar) {
                case CHAR_CONTROL_SET_COLOR: {
                    u16 color = CharCode_FormatArgParam(printer->template.toPrint.raw, 0);

                    if (color == CHAR_CONTROL_SET_COLOR_FROM_CACHE) {
                        u8 cacheColor = printer->template.cacheColor;

                        printer->template.cacheColor = (printer->template.fgColor - 1) / 2 + COLOR_CACHE_OFFSET;

                        if (!COLOR_CACHE_IS_VALID(cacheColor)) {
                            break;
                        }

                        color = cacheColor - COLOR_CACHE_OFFSET;
                    } else if (color >= COLOR_CACHE_OFFSET) {
                        printer->template.cacheColor = color;
                        break;
                    }

                    printer->template.fgColor = color * 2 + 1;
                    printer->template.shadowColor = color * 2 + 2;

                    Text_GenerateFontHalfRowLookupTable(printer->template.fgColor, printer->template.bgColor, printer->template.shadowColor);
                }
                break;

                case CHAR_CONTROL_CALLBACK:
                    printer->callbackParam = CharCode_FormatArgParam(printer->template.toPrint.raw, 0);
                    printer->template.toPrint.raw = CharCode_SkipFormatArg(printer->template.toPrint.raw);
                    return RENDER_UPDATE;

                case CHAR_CONTROL_CURSOR_X:
                    printer->template.currX = CharCode_FormatArgParam(printer->template.toPrint.raw, 0);
                    break;

                case CHAR_CONTROL_CURSOR_Y:
                    printer->template.currY = CharCode_FormatArgParam(printer->template.toPrint.raw, 0);
                    break;

                case CHAR_CONTROL_SET_SIZE: {
                    u16 percentScale = CharCode_FormatArgParam(printer->template.toPrint.raw, 0);

                    switch (percentScale) {
                        case 100:
                            printer->template.glyphTable = 0;
                            printer->template.dummy1A = 0;
                            break;
                        case 200:
                            printer->template.glyphTable = 0xfffc;
                            printer->template.dummy1A = 0;
                            break;
                    }
                }
                break;
                default:
                    printf("RenderText warning: unknown char\n");
            }

            printer->template.toPrint.raw = CharCode_SkipFormatArg(printer->template.toPrint.raw);
            return RENDER_REPEAT;
    }

    const TextGlyph *glyph = Font_TryLoadGlyph(substruct->fontID, currChar);
    Window_CopyGlyph(printer->template.window, glyph->gfx, glyph->width, glyph->height, printer->template.currX, printer->template.currY,
                     printer->template.glyphTable);

    printer->template.currX += glyph->width + printer->template.letterSpacing;
    return RENDER_PRINT;
}
