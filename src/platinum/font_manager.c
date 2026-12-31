#include "platinum/font_manager.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/enums/charcode.h"

#include "platinum/heap.h"
#include "platinum/narc.h"
#include "render_text.h"
#include "platinum/text.h"

static void FontManager_Init(FontManager *fontManager, enum NarcID narcID, uint32_t arcFileIdx, bool isMonospace);

static void FontManager_FreeWidthsAndNARC(FontManager *fontManager);

static void FontManager_LoadGlyphs(FontManager *fontManager, enum GlyphAccessMode glyphAccessMode);

static void FontManager_LoadGlyphImmediate(FontManager *fontManager);

static void FontManager_LoadGlyphLazy(FontManager *fontManager);

static void FontManager_FreeGlyphs(FontManager *fontManager);

static void FontManager_FreeGlyphImmediate(FontManager *fontManager);

static void FontManager_FreeGlyphLazy(FontManager *fontManager);

static void DecompressGlyph_FromRAM(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph);

static void DecompressGlyph_FromNARC(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph);

static uint8_t GlyphWidthFunc_VariableWidth(const FontManager *fontManager, uint32_t glyphIdx);

static uint8_t GlyphWidthFunc_FixedWidth(const FontManager *fontManager, uint32_t glyphIdx);

static const uint8_t sGlyphShapes[][2] = {{GLYPH_SHAPE_8x8, GLYPH_SHAPE_8x16,}, {GLYPH_SHAPE_16x8, GLYPH_SHAPE_16x16,},};

static void (*const sLoadGlyphFuncs[])(FontManager *fontManager) = {
    [GLYPH_ACCESS_MODE_IMMEDIATE] = FontManager_LoadGlyphImmediate, [GLYPH_ACCESS_MODE_LAZY] = FontManager_LoadGlyphLazy,
};

static void (*const sFreeGlyphFuncs[])(FontManager *fontManager) = {
    [GLYPH_ACCESS_MODE_IMMEDIATE] = FontManager_FreeGlyphImmediate, [GLYPH_ACCESS_MODE_LAZY] = FontManager_FreeGlyphLazy
};

FontManager *FontManager_New(enum NarcID narcID, uint32_t arcFileIdx, enum GlyphAccessMode glyphAccessMode, bool isMonospace) {
    FontManager *fontManager = Heap_Alloc(sizeof(FontManager));

    if (fontManager) {
        FontManager_Init(fontManager, narcID, arcFileIdx, isMonospace);
        FontManager_LoadGlyphs(fontManager, glyphAccessMode);
    }

    return fontManager;
}

void FontManager_Delete(FontManager *fontManager) {
    FontManager_FreeGlyphs(fontManager);
    FontManager_FreeWidthsAndNARC(fontManager);
    Heap_Free(fontManager);
}

void FontManager_SwitchGlyphAccessMode(FontManager *fontManager, enum GlyphAccessMode glyphAccessMode) {
    if (fontManager->glyphAccessMode != glyphAccessMode) {
        FontManager_FreeGlyphs(fontManager);
        FontManager_LoadGlyphs(fontManager, glyphAccessMode);
    }
}

static void FontManager_Init(FontManager *fontManager, enum NarcID narcID, uint32_t arcFileIdx, bool isMonospace) {
    fontManager->narc = NARC_ctor(narcID);

    if (!fontManager->narc) {
        return;
    }

    NARC_ReadFromMember(fontManager->narc, arcFileIdx, 0, sizeof(FontHeader), &(fontManager->header));

    fontManager->isMonospace = isMonospace;

    if (isMonospace) {
        fontManager->glyphWidths = nullptr;
        fontManager->glyphWidthFunc = GlyphWidthFunc_FixedWidth;
    } else {
        GF_ASSERT(fontManager->header.widthTableOffset);

        fontManager->glyphWidths = Heap_Alloc(fontManager->header.numGlyphs);
        fontManager->glyphWidthFunc = GlyphWidthFunc_VariableWidth;

        NARC_ReadFromMember(fontManager->narc, arcFileIdx, fontManager->header.widthTableOffset, fontManager->header.numGlyphs, fontManager->glyphWidths);
    }

    GF_ASSERT(fontManager->header.glyphWidth <= 2 && fontManager->header.glyphHeight <= 2);

    fontManager->glyphShape = sGlyphShapes[fontManager->header.glyphWidth - 1][fontManager->header.glyphHeight - 1];
    fontManager->glyphSize = 16 * fontManager->header.glyphWidth * fontManager->header.glyphHeight;

    fontManager->arcFileIdx = arcFileIdx;
}

static void FontManager_FreeWidthsAndNARC(FontManager *fontManager) {
    if (fontManager->glyphWidths) {
        Heap_Free(fontManager->glyphWidths);
    }

    if (fontManager->narc) {
        NARC_dtor(fontManager->narc);
    }
}

static void FontManager_LoadGlyphs(FontManager *fontManager, enum GlyphAccessMode glyphAccessMode) {
    fontManager->glyphAccessMode = glyphAccessMode;
    sLoadGlyphFuncs[glyphAccessMode](fontManager);
}

static void FontManager_LoadGlyphImmediate(FontManager *fontManager) {
    uint32_t size = fontManager->glyphSize * fontManager->header.numGlyphs;

    fontManager->narcBuf = Heap_Alloc(size);
    fontManager->glyphBitmapFunc = DecompressGlyph_FromRAM;

    NARC_ReadFromMember(fontManager->narc, fontManager->arcFileIdx, fontManager->header.size, size, fontManager->narcBuf);
}

static void FontManager_LoadGlyphLazy(FontManager *fontManager) {
    fontManager->glyphBitmapFunc = DecompressGlyph_FromNARC;
}

static void FontManager_FreeGlyphs(FontManager *fontManager) {
    sFreeGlyphFuncs[fontManager->glyphAccessMode](fontManager);
}

static void FontManager_FreeGlyphImmediate(FontManager *fontManager) {
    Heap_Free(fontManager->narcBuf);
    fontManager->narcBuf = nullptr;
}

static void FontManager_FreeGlyphLazy(FontManager *fontManager) {
}

void FontManager_TryLoadGlyph(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph) {
    if (c <= fontManager->header.numGlyphs) {
        c--;
    } else {
        c = CHAR_QUESTION - 1;
    }

    fontManager->glyphBitmapFunc(fontManager, c, outGlyph);
}

static void DecompressGlyph_FromRAM(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph) {
    uint8_t *tiles = fontManager->narcBuf + (c * fontManager->glyphSize);

    switch (fontManager->glyphShape) {
        case GLYPH_SHAPE_8x8:
            Text_DecompressGlyph(tiles + 0x00, outGlyph->gfx + 0x00);
            break;

        case GLYPH_SHAPE_8x16:
            Text_DecompressGlyph(tiles + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(tiles + 0x10, outGlyph->gfx + 0x40);
            break;

        case GLYPH_SHAPE_16x8:
            Text_DecompressGlyph(tiles + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(tiles + 0x10, outGlyph->gfx + 0x20);
            break;

        case GLYPH_SHAPE_16x16:
            Text_DecompressGlyph(tiles + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(tiles + 0x10, outGlyph->gfx + 0x20);
            Text_DecompressGlyph(tiles + 0x20, outGlyph->gfx + 0x40);
            Text_DecompressGlyph(tiles + 0x30, outGlyph->gfx + 0x60);
            break;
    }

    outGlyph->width = fontManager->glyphWidthFunc(fontManager, c);
    outGlyph->height = fontManager->header.maxHeight;
}

static void DecompressGlyph_FromNARC(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph) {
    NARC_ReadFromMember(fontManager->narc, fontManager->arcFileIdx, fontManager->header.size + c * fontManager->glyphSize, fontManager->glyphSize,
                        (void*)fontManager->glyphBuf);

    switch (fontManager->glyphShape) {
        case GLYPH_SHAPE_8x8:
            Text_DecompressGlyph(fontManager->glyphBuf + 0x00, outGlyph->gfx + 0x00);
            break;

        case GLYPH_SHAPE_8x16:
            Text_DecompressGlyph(fontManager->glyphBuf + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(fontManager->glyphBuf + 0x10, outGlyph->gfx + 0x40);
            break;

        case GLYPH_SHAPE_16x8:
            Text_DecompressGlyph(fontManager->glyphBuf + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(fontManager->glyphBuf + 0x10, outGlyph->gfx + 0x20);
            break;

        case GLYPH_SHAPE_16x16:
            Text_DecompressGlyph(fontManager->glyphBuf + 0x00, outGlyph->gfx + 0x00);
            Text_DecompressGlyph(fontManager->glyphBuf + 0x10, outGlyph->gfx + 0x20);
            Text_DecompressGlyph(fontManager->glyphBuf + 0x20, outGlyph->gfx + 0x40);
            Text_DecompressGlyph(fontManager->glyphBuf + 0x30, outGlyph->gfx + 0x60);
            break;
    }

    outGlyph->width = fontManager->glyphWidthFunc(fontManager, c);
    outGlyph->height = fontManager->header.maxHeight;
}

uint32_t FontManager_CalcStringWidth(const FontManager *fontManager, const charcode_t *str, uint32_t letterSpacing) {
    uint32_t len = 0;

    while (*str != CHAR_EOS) {
        len += fontManager->glyphWidthFunc(fontManager, *str - 1) + letterSpacing;
        str++;
    }

    return len - letterSpacing;
}

bool FontManager_AreAllCharsValid(const FontManager *fontManager, const charcode_t *str) {
    while (*str != CHAR_EOS) {
        if (*str - 1 >= fontManager->header.numGlyphs) {
            return false;
        }

        str++;
    }

    return true;
}

static uint8_t GlyphWidthFunc_VariableWidth(const FontManager *fontManager, uint32_t glyphIdx) {
    if (glyphIdx < fontManager->header.numGlyphs) {
        return fontManager->glyphWidths[glyphIdx];
    }
    return fontManager->glyphWidths[CHAR_QUESTION - 1];
}

static uint8_t GlyphWidthFunc_FixedWidth(const FontManager *fontManager, uint32_t glyphIdx) {
    return fontManager->header.maxWidth;
}

uint32_t FontManager_CalcMaxLineWidth(const FontManager *fontManager, const charcode_t *str, uint32_t letterSpacing) {
    uint32_t maxLen = 0, lineLen = 0;

    while (*str != CHAR_EOS) {
        if (*str == CHAR_CR) {
            if (maxLen < lineLen - letterSpacing) {
                maxLen = lineLen - letterSpacing;
            }

            lineLen = 0;
            str++;
        } else {
            lineLen += fontManager->glyphWidthFunc(fontManager, *str - 1) + letterSpacing;
            str++;
        }
    }

    if (maxLen < lineLen - letterSpacing) {
        maxLen = lineLen - letterSpacing;
    }

    return maxLen;
}
