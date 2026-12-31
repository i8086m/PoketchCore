#pragma once

#include "platinum/bg_window.h"
#include "platinum/string_gf.h"

#define COLOR_CACHE_OFFSET                100
#define COLOR_CACHE_RANGE                 7
#define COLOR_CACHE_MAX                   (COLOR_CACHE_OFFSET + COLOR_CACHE_RANGE)
#define COLOR_CACHE_IS_VALID(param)       (param >= COLOR_CACHE_OFFSET && param < COLOR_CACHE_MAX)

typedef struct TextGlyph {
    uint8_t gfx[128];
    uint8_t width;
    uint8_t height;
} TextGlyph;

union StringToPrint {
    const charcode_t *raw;
    const String *string;
};

typedef struct TextPrinterTemplate {
    union StringToPrint toPrint;
    Window *window;
    uint8_t dummy08;
    uint8_t fontID;
    uint8_t x;
    uint8_t y;
    uint16_t currX;
    uint16_t currY;
    uint16_t letterSpacing;
    uint16_t lineSpacing;
    uint8_t dummy14;
    uint8_t fgColor;
    uint8_t bgColor;
    uint8_t shadowColor;
    uint16_t glyphTable;
    uint8_t dummy1A;
    uint8_t cacheColor;
} TextPrinterTemplate;

typedef bool (*TextPrinterCallback)(TextPrinterTemplate *, uint16_t);

typedef struct TextPrinterSubstruct {
    uint8_t fontID: 4;
    uint8_t speedUp: 1;
    uint8_t dummy: 3;
    uint8_t scrollArrowDelay: 5;
    uint8_t scrollArrowYPosIdx: 2;
    uint8_t fontIDSet: 1;
    uint8_t autoScrollDelay: 8;
} TextPrinterSubstruct;

typedef struct TextPrinter {
    TextPrinterTemplate template;
    TextPrinterCallback callback;
    uint8_t substruct[7];
    uint8_t active;
    uint8_t id;
    uint8_t callbackResult;
    uint16_t callbackParam;
    void *iconGfx;
} TextPrinter;

enum RenderResult {
    RENDER_PRINT,
    RENDER_FINISH,
    RENDER_REPEAT, // Run render function again, if e.g. a control code is encountered.
    RENDER_UPDATE,
};


enum RenderResult RenderText(TextPrinter *printer);
