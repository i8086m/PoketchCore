#pragma once

#include <nitro/vec_math.h>
#include "nitro/gx/gx.h"


#define TILEMAP_COPY_SRC_FLAT 0 // source dimensions are equal to dest dimensions
#define TILEMAP_COPY_SRC_RECT 1 // dest dimensions carve a window from source

#define TILEMAP_FILL_VAL_KEEP_PALETTE     16 // do not replace the selected palette index
#define TILEMAP_FILL_VAL_INCLUDES_PALETTE 17


#define PIXEL_FILL(color) (((color) << 4) | (color))

enum BgLayer {
    BG_LAYER_SUB_0 = 4,
    BG_LAYER_SUB_1,
    BG_LAYER_SUB_2,
    BG_LAYER_SUB_3,

    BG_LAYER_MAX,
};

enum BgType {
    BG_TYPE_STATIC = 0,
};

enum BgControlParam {
    BG_CONTROL_PARAM_COLOR_MODE = 0,
    BG_CONTROL_PARAM_SCREEN_BASE,
    BG_CONTROL_PARAM_CHAR_BASE,
    BG_CONTROL_PARAM_SCREEN_SIZE,
};

enum BgOffsetUpdateOp {
    BG_OFFSET_UPDATE_SET_X = 0,
    BG_OFFSET_UPDATE_ADD_X,
    BG_OFFSET_UPDATE_SUB_X,
    BG_OFFSET_UPDATE_SET_Y,
    BG_OFFSET_UPDATE_ADD_Y,
    BG_OFFSET_UPDATE_SUB_Y,
};


enum BgScreenSize {
    BG_SCREEN_SIZE_128x128 = 0,
    BG_SCREEN_SIZE_256x256,
    BG_SCREEN_SIZE_256x512,
    BG_SCREEN_SIZE_512x256,
    BG_SCREEN_SIZE_512x512,
    BG_SCREEN_SIZE_1024x1024,
};

enum BgColorMode {
    BG_COLOR_MODE_4BPP = 0,
    BG_COLOR_MODE_8BPP,
};

enum ScrollDirection {
    SCROLL_DIRECTION_UP = 0,
    SCROLL_DIRECTION_DOWN,
    SCROLL_DIRECTION_LEFT,
    SCROLL_DIRECTION_RIGHT,
};

typedef struct Bitmap {
    const uint8_t *pixels;
    uint16_t width;
    uint16_t height;
} Bitmap;

typedef struct BgTemplate {
    uint32_t x;
    uint32_t y;
    uint32_t bufferSize;
    uint32_t baseTile;
    uint8_t screenSize;
    uint8_t colorMode;
    uint8_t screenBase;
    uint8_t charBase;
    uint8_t bgExtPltt;
    uint8_t priority;
    uint8_t areaOver;
    BOOL mosaic;
} BgTemplate;

typedef struct Background {
    void *tilemapBuffer;
    uint32_t bufferSize;
    uint32_t baseTile;

    int xOffset;
    int yOffset;

    uint8_t screenSize;
    uint8_t colorMode;
    uint8_t tileSize;

    uint16_t rotation;

    float xScale;
    float yScale;
    int xCenter;
    int yCenter;
} Background;

typedef struct BgConfig {
    uint16_t scrollScheduled;
    uint16_t bufferTransferScheduled;
    Background bgs[8];
} BgConfig;

typedef struct WindowTemplate {
    uint8_t bgLayer;
    uint8_t tilemapLeft;
    uint8_t tilemapTop;
    uint8_t width;
    uint8_t height;
    uint8_t palette;
    uint16_t baseTile;
} WindowTemplate;

typedef struct Window {
    BgConfig *bgConfig;
    uint8_t bgLayer;
    uint8_t tilemapLeft;
    uint8_t tilemapTop;
    uint8_t width;
    uint8_t height;
    uint8_t palette;
    uint16_t baseTile: 15;
    uint16_t colorMode: 1;
    void *pixels;
} Window;


BgConfig *BgConfig_New();

void Bg_InitFromTemplate(BgConfig *bgConfig, uint8_t bgLayer, const BgTemplate *bgTemplate, uint8_t bgType);

void Bg_FreeTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer);

void Bg_SetOffset(BgConfig *bgConfig, uint8_t bgLayer, uint8_t bgOffsetUpdateOp, int val);

void Bg_CopyTilemapBufferToVRAM(BgConfig *bgConfig, uint8_t bgLayer);

void Bg_CopyTilemapBufferRangeToVRAM(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t offset);

void Bg_LoadTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size);

void Bg_LoadTiles(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t tileStart);

void Bg_LoadTilesToVRAM(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t offset);

void Bg_FillTilesRange(BgConfig *bgConfig, uint32_t bgLayer, uint32_t fillVal, uint32_t numTiles, uint32_t offset);

void Bg_LoadToTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, const void *src, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight);

void Bg_CopyToTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight, const void *src, uint8_t srcX, uint8_t srcY, uint8_t srcWidth,
                          uint8_t srcHeight);

void Bg_FillTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, uint16_t fillVal, uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t palette);

void Bg_FillTilemap(BgConfig *bgConfig, uint8_t bgLayer, uint16_t fillVal);

void *Bg_GetTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer);

void Bitmap_FillRect4bpp(const Bitmap *bitmap, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fillVal);

void Bitmap_FillRect8bpp(const Bitmap *bitmap, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fillVal);

Window *Window_New(uint8_t numWindows);

void Window_Init(Window *window);

void Window_Add(BgConfig *bgConfig, Window *window, uint8_t bgLayer, uint8_t tilemapLeft, uint8_t tilemapTop, uint8_t width, uint8_t height, uint8_t palette, uint16_t baseTile);

void Window_AddFromTemplate(BgConfig *bgConfig, Window *window, const WindowTemplate *template);

void Window_Remove(Window *window);

void Window_CopyToVRAM(Window *window);

void Window_PutToTilemap(Window *window);

void Window_LoadTiles(Window *window);

void Window_FillTilemap(Window *window, uint8_t val);

void Window_FillRectWithColor(Window *window, uint8_t color, uint16_t x, uint16_t y, uint16_t width, uint16_t height);

void Window_CopyGlyph(Window *window, const uint8_t *glyphPixels, uint16_t srcWidth, uint16_t srcHeight, uint16_t destX, uint16_t destY, uint16_t table);
