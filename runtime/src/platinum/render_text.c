#include "render_text.h"

#include "enums/charcode.h"

#include "bg_window.h"
#include "font.h"


enum RenderResult RenderText(TextPrinter *printer) {
    TextPrinterSubstruct *substruct = (TextPrinterSubstruct *) printer->substruct;

    charcode_t currChar = *printer->template.toPrint.raw;
    printer->template.toPrint.raw++;

    switch (currChar) {
        case CHAR_EOS:
            return RENDER_FINISH;

        case CHAR_CR:
            printer->template.currX = printer->template.x;
            printer->template.currY += Font_GetAttribute(printer->template.fontID, 1) + printer->template.lineSpacing;
            return RENDER_REPEAT;
    }

    const TextGlyph *glyph = Font_TryLoadGlyph(substruct->fontID, currChar);
    Window_CopyGlyph(printer->template.window, glyph->gfx, glyph->width, glyph->height, printer->template.currX, printer->template.currY,
                     printer->template.glyphTable);

    printer->template.currX += glyph->width + printer->template.letterSpacing;
    return RENDER_PRINT;
}
