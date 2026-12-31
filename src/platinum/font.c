#include "platinum/font.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/narc.h"

#include "platinum/font_manager.h"
#include "platinum/heap.h"
#include "render_text.h"
#include "platinum/string_gf.h"
#include "platinum/text.h"

#include "fonts/pl_font.naix"

typedef struct {
    TextGlyph curGlyph;
    void *data[FONT_MAX];
    FontManager *fontManagers[FONT_MAX];
} FontWork;

static const struct {
    uint16_t arcFileIdx;
    uint16_t isMonospace;
} sFontArchiveData[FONT_MAX] = {
    [FONT_SYSTEM] = {.arcFileIdx = font_system_NFGR, .isMonospace = false,}, [FONT_MESSAGE] = {.arcFileIdx = font_message_NFGR, .isMonospace = false,},
    [FONT_SUBSCREEN] = {.arcFileIdx = font_subscreen_NFGR, .isMonospace = false,}, [FONT_UNOWN] = {.arcFileIdx = font_unown_NFGR, .isMonospace = false,},
};

static const FontAttributes sFontAttributes[FONT_MAX + 1] = {
    [FONT_SYSTEM] = {.maxLetterWidth = 11, .maxLetterHeight = 16, .letterSpacing = 0, .lineSpacing = 0, .fgColor = 1, .bgColor = 15, .shadowColor = 2,},
    [FONT_MESSAGE] = {.maxLetterWidth = 11, .maxLetterHeight = 16, .letterSpacing = 0, .lineSpacing = 0, .fgColor = 1, .bgColor = 15, .shadowColor = 2,},
    [FONT_SUBSCREEN] = {.maxLetterWidth = 11, .maxLetterHeight = 16, .letterSpacing = 0, .lineSpacing = 0, .fgColor = 1, .bgColor = 15, .shadowColor = 2,},
    [FONT_UNOWN] = {.maxLetterWidth = 11, .maxLetterHeight = 16, .letterSpacing = 0, .lineSpacing = 0, .fgColor = 1, .bgColor = 15, .shadowColor = 2,},
};

static FontWork work;
static FontWork *sFontWork = nullptr;

void Fonts_Init() {
    sFontWork = &work;

    for (int i = 0; i < NELEMS(sFontArchiveData); i++) {
        sFontWork->data[i] = nullptr;
        sFontWork->fontManagers[i] = nullptr;
    }

    Text_SetFontAttributesPtr(sFontAttributes);
}

void Font_InitManager(enum Font font) {
    sFontWork->fontManagers[font] = FontManager_New(NARC_INDEX_GRAPHIC__PL_FONT, sFontArchiveData[font].arcFileIdx, GLYPH_ACCESS_MODE_LAZY,
                                                    sFontArchiveData[font].isMonospace);
}

void Font_Free(enum Font font) {
    GF_ASSERT(font < FONT_MAX);

    if (sFontWork->data[font] != nullptr) {
        int i;
        for (i = 0; i < NELEMS(sFontArchiveData); i++) {
            if (i != font && sFontArchiveData[i].arcFileIdx == sFontArchiveData[font].arcFileIdx && sFontWork->fontManagers[i] != nullptr) {
                sFontWork->data[i] = sFontWork->data[font];
                break;
            }
        }

        if (i == NELEMS(sFontArchiveData)) {
            Heap_Free(sFontWork->data[font]);
            sFontWork->data[font] = nullptr;
        }
    }

    if (sFontWork->fontManagers[font] != nullptr) {
        FontManager_Delete(sFontWork->fontManagers[font]);
        sFontWork->fontManagers[font] = nullptr;
    }
}

const TextGlyph *Font_TryLoadGlyph(enum Font font, charcode_t c) {
    FontManager_TryLoadGlyph(sFontWork->fontManagers[font], c, &sFontWork->curGlyph);
    return &sFontWork->curGlyph;
}

enum RenderResult Font_RenderText(enum Font font, TextPrinter *printer) {
    TextPrinterSubstruct *substruct = (TextPrinterSubstruct *) printer->substruct;

    if (!substruct->fontIDSet) {
        substruct->fontID = font;
        substruct->fontIDSet = true;
    }

    return RenderText(printer);
}

uint32_t Font_CalcStringWidth(enum Font font, const String *string, uint32_t letterSpacing) {
    GF_ASSERT(sFontWork->fontManagers[font] != nullptr);
    return FontManager_CalcStringWidth(sFontWork->fontManagers[font], String_GetData(string), letterSpacing);
}

uint8_t Font_GetAttribute(uint8_t font, uint8_t attribute) {
    uint8_t result = 0;

    switch (attribute) {
        case FONTATTR_MAX_LETTER_WIDTH:
            result = sFontAttributes[font].maxLetterWidth;
            break;

        case FONTATTR_MAX_LETTER_HEIGHT:
            result = sFontAttributes[font].maxLetterHeight;
            break;

        case FONTATTR_LETTER_SPACING:
            result = sFontAttributes[font].letterSpacing;
            break;

        case FONTATTR_LINE_SPACING:
            result = sFontAttributes[font].lineSpacing;
            break;

        case FONTATTR_DUMMY:
            result = sFontAttributes[font].dummy;
            break;

        case FONTATTR_FG_COLOR:
            result = sFontAttributes[font].fgColor;
            break;

        case FONTATTR_BG_COLOR:
            result = sFontAttributes[font].bgColor;
            break;

        case FONTATTR_SHADOW_COLOR:
            result = sFontAttributes[font].shadowColor;
            break;
    }

    return result;
}

uint32_t Font_CalcMaxLineWidth(enum Font font, const String *string, uint32_t letterSpacing) {
    GF_ASSERT(sFontWork->fontManagers[font] != nullptr);
    return FontManager_CalcMaxLineWidth(sFontWork->fontManagers[font], String_GetData(string), letterSpacing);
}

uint32_t Font_CalcCenterAlignment(enum Font font, const String *string, uint32_t letterSpacing, uint32_t windowWidth) {
    uint32_t width = Font_CalcStringWidth(font, string, letterSpacing);

    return width < windowWidth ? (windowWidth - width) / 2 : 0;
}
