#pragma once

#include "font.h"
#include "string_gf.h"
#include "platinum/narc.h"

enum GlyphShape {
    GLYPH_SHAPE_8x8 = 0,
    GLYPH_SHAPE_8x16,
    GLYPH_SHAPE_16x8,
    GLYPH_SHAPE_16x16,

    GLYPH_SHAPE_MAX,
};

typedef struct FontManager FontManager;


typedef uint8_t (*GlyphWidthFunc)(const FontManager *fontManager, uint32_t glyph);

typedef struct FontHeader {
    uint32_t size;
    uint32_t widthTableOffset;
    uint32_t numGlyphs;
    uint8_t maxWidth;
    uint8_t maxHeight;
    uint8_t glyphWidth;
    uint8_t glyphHeight;
} FontHeader;

struct FontManager {
    enum GlyphShape glyphShape;
    uint32_t glyphSize;
    uint8_t *narcBuf;
    uint8_t glyphBuf[64];
    NARC *narc;
    uint32_t arcFileIdx;
    FontHeader header;
    bool isMonospace;
    GlyphWidthFunc glyphWidthFunc;
    uint8_t *glyphWidths;
};

FontManager *FontManager_New(enum NarcID narcID, uint32_t arcFileIdx, bool isMonospace);

void FontManager_Delete(FontManager *fontManager);

void FontManager_TryLoadGlyph(const FontManager *fontManager, charcode_t c, TextGlyph *outGlyph);

uint32_t FontManager_CalcStringWidth(const FontManager *fontManager, const charcode_t *str, uint32_t letterSpacing);

bool FontManager_AreAllCharsValid(const FontManager *fontManager, const charcode_t *str);

uint32_t FontManager_CalcMaxLineWidth(const FontManager *fontManager, const charcode_t *str, uint32_t letterSpacing);
