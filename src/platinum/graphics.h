#pragma once


#include "platinum/bg_window.h"
#include "platinum/narc.h"

#include "nitro/g2d/g2d_Data.h"


enum PaletteLoadLocation {
    PAL_LOAD_SUB_BG = 0,
    PAL_LOAD_SUB_OBJ,
};

enum ImageMappingLayout {
    IMAGE_MAPPING_LAYOUT_1D = 0,
    IMAGE_MAPPING_LAYOUT_2D,
};

void *LoadCompressedMemberFromNARC(enum NarcID narcID, uint32_t narcMemberIdx);

void *LoadMemberFromNARC(enum NarcID narcID, uint32_t narcMemberIdx, bool compressed, bool allocAtEnd);

void *LoadMemberFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, bool compressed, bool allocAtEnd);

uint32_t Graphics_LoadTilesToBgLayer(enum NarcID narcID, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, bool compressed);

void Graphics_LoadTilemapToBgLayer(enum NarcID narcID, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, bool compressed);

void Graphics_LoadPalette(enum NarcID narcID, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t palOffset, uint32_t size);

void Graphics_LoadPaletteWithSrcOffset(enum NarcID narcID, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t srcOffset, uint32_t palOffset, uint32_t size);

uint32_t Graphics_LoadObjectTiles(enum NarcID narcID, uint32_t narcMemberIdx, uint32_t offset, uint32_t size, bool compressed);


void *Graphics_GetScrnData(enum NarcID narcID, uint32_t narcMemberIdx, bool compressed, NNSG2dScreenData **outScreenData);


uint32_t Graphics_LoadTilesToBgLayerFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, bool compressed);

void Graphics_LoadTilemapToBgLayerFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, bool compressed);

void Graphics_LoadPaletteFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t offset, uint32_t size);

void *Graphics_GetPlttData(enum NarcID narcID, uint32_t narcMemberIdx, NNSG2dPaletteData **outPaletteData);
