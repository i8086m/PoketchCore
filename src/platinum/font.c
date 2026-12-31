#include "platinum/font.h"
#include "platinum/narc.h"

#include "platinum/font_manager.h"
#include "enums/charcode.h"
#include "platinum/string_gf.h"
#include "platinum/text.h"

#include "fonts/pl_font.naix"

typedef struct {
    TextGlyph curGlyph;
    FontManager *fontManagers[FONT_MAX];
} FontWork;

static const uint16_t sFontArchiveIndices[FONT_MAX] = {
    [FONT_SYSTEM] = font_system_NFGR,
    [FONT_SUBSCREEN] = font_subscreen_NFGR,
};

static FontWork sFontWork;


void Font_InitManager(enum Font font) {
    sFontWork.fontManagers[font] = FontManager_New(NARC_INDEX_GRAPHIC__PL_FONT, sFontArchiveIndices[font]);
}

void Font_Free(enum Font font) {
    GF_ASSERT(font < FONT_MAX);

    if (sFontWork.fontManagers[font] != nullptr) {
        FontManager_Delete(sFontWork.fontManagers[font]);
        sFontWork.fontManagers[font] = nullptr;
    }
}

const TextGlyph *Font_TryLoadGlyph(enum Font font, charcode_t c) {
    FontManager_TryLoadGlyph(sFontWork.fontManagers[font], c, &sFontWork.curGlyph);
    return &sFontWork.curGlyph;
}

RenderResult Font_RenderText(TextPrinter *printer) {
    charcode_t currChar = *printer->toPrint.raw;
    const uint32_t maxFontLetterHeight = 16;
    printer->toPrint.raw++;

    switch (currChar) {
        case CHAR_EOS:
            return RENDER_FINISH;

        case CHAR_CR:
            printer->currX = printer->x;
            printer->currY += maxFontLetterHeight + printer->lineSpacing;
            return RENDER_REPEAT;
    }

    const TextGlyph *glyph = Font_TryLoadGlyph(printer->fontID, currChar);
    Window_CopyGlyph(printer->window, glyph->gfx, glyph->width, glyph->height, printer->currX, printer->currY,
                     printer->glyphTable);

    printer->currX += glyph->width + printer->letterSpacing;
    return RENDER_PRINT;
}


uint32_t Font_CalcStringWidth(enum Font font, const String *string, uint32_t letterSpacing) {
    GF_ASSERT(sFontWork.fontManagers[font] != nullptr);
    return FontManager_CalcStringWidth(sFontWork.fontManagers[font], String_GetData(string), letterSpacing);
}

uint32_t Font_CalcMaxLineWidth(enum Font font, const String *string, uint32_t letterSpacing) {
    GF_ASSERT(sFontWork.fontManagers[font] != nullptr);
    return FontManager_CalcMaxLineWidth(sFontWork.fontManagers[font], String_GetData(string), letterSpacing);
}
