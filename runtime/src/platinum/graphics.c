#include "graphics.h"

#include <nitro.h>
#include <stdio.h>
#include <string.h>

#include "bg_window.h"
#include "heap.h"
#include "narc.h"
#include "nitro/uncompress.h"
#include "nitro/gx/gx_load.h"


static uint32_t LoadTilesToBgLayer(void *ncgrBuffer, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size);

static void LoadTilemapToBgLayer(void *nscrBuffer, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size);

static uint32_t LoadObjectTiles(void *ncgrBuffer, uint32_t offset, uint32_t size);

static void LoadPaletteWithSrcOffset(void *nclrBuffer, enum PaletteLoadLocation loadLocation, uint32_t srcOffset, uint32_t offset, uint32_t size);

uint32_t Graphics_LoadTilesToBgLayer(enum NarcID narcID, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, BOOL compressed) {
    void *ncgrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, compressed, FALSE);
    return LoadTilesToBgLayer(ncgrBuffer, bgConfig, bgLayer, offset, size);
}

void Graphics_LoadTilemapToBgLayer(enum NarcID narcID, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, BOOL compressed) {
    void *nscrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, compressed, TRUE);
    LoadTilemapToBgLayer(nscrBuffer, bgConfig, bgLayer, offset, size);
}

void Graphics_LoadPalette(enum NarcID narcID, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t palOffset, uint32_t size) {
    Graphics_LoadPaletteWithSrcOffset(narcID, narcMemberIdx, loadLocation, 0, palOffset, size);
}

void Graphics_LoadPaletteWithSrcOffset(enum NarcID narcID, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t srcOffset, uint32_t palOffset, uint32_t size) {
    void *nclrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, FALSE, TRUE);
    LoadPaletteWithSrcOffset(nclrBuffer, loadLocation, srcOffset, palOffset, size);
}

uint32_t Graphics_LoadObjectTiles(enum NarcID narcID, uint32_t narcMemberIdx, uint32_t offset, uint32_t size, BOOL compressed) {
    void *ncgrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, compressed, TRUE);
    return LoadObjectTiles(ncgrBuffer, offset, size);
}


void *Graphics_GetScrnData(enum NarcID narcID, uint32_t narcMemberIdx, BOOL compressed, NNSG2dScreenData **outScreenData) {
    void *nscrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, compressed, FALSE);

    if (nscrBuffer != NULL) {
        if (NNS_G2dGetUnpackedScreenData(nscrBuffer, outScreenData) == 0) {
            Heap_Free(nscrBuffer);
            return NULL;
        }
    }

    return nscrBuffer;
}

void *Graphics_GetPlttData(enum NarcID narcID, uint32_t narcMemberIdx, NNSG2dPaletteData **outPaletteData) {
    void *nclrBuffer = LoadMemberFromNARC(narcID, narcMemberIdx, FALSE, FALSE);

    if (nclrBuffer != NULL) {
        if (NNS_G2dGetUnpackedPaletteData(nclrBuffer, outPaletteData) == 0) {
            Heap_Free(nclrBuffer);
            return NULL;
        }
    }

    return nclrBuffer;
}

void *LoadCompressedMemberFromNARC(enum NarcID narcID, uint32_t narcMemberIdx) {
    return LoadMemberFromNARC(narcID, narcMemberIdx, TRUE, FALSE);
}


void *LoadMemberFromNARC(enum NarcID narcID, uint32_t narcMemberIdx, BOOL compressed, BOOL allocAtEnd) {
    void *data;

    if (compressed || allocAtEnd == TRUE) {
        data = Heap_Alloc(NARC_GetMemberSizeByIndexPair(narcID, narcMemberIdx));
    } else {
        data = Heap_Alloc(NARC_GetMemberSizeByIndexPair(narcID, narcMemberIdx));
    }

    if (data != NULL) {
        NARC_ReadWholeMemberByIndexPair(data, narcID, narcMemberIdx);

        if (compressed) {
            void *uncompBuf;

            if (allocAtEnd == FALSE) {
                uncompBuf = Heap_Alloc(MI_GetUncompressedSize(data));
            } else {
                uncompBuf = Heap_Alloc(MI_GetUncompressedSize(data));
            }

            if (uncompBuf) {
                MI_UncompressLZ8(data, uncompBuf);
                Heap_Free(data);
            }

            data = uncompBuf;
        }
    }

    return data;
}


uint32_t Graphics_LoadTilesToBgLayerFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, BOOL compressed) {
    void *ncgrBuffer = LoadMemberFromOpenNARC(narc, narcMemberIdx, compressed, FALSE);
    return LoadTilesToBgLayer(ncgrBuffer, bgConfig, bgLayer, offset, size);
}

void Graphics_LoadTilemapToBgLayerFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size, BOOL compressed) {
    void *nscrBuffer = LoadMemberFromOpenNARC(narc, narcMemberIdx, compressed, TRUE);
    LoadTilemapToBgLayer(nscrBuffer, bgConfig, bgLayer, offset, size);
}

void Graphics_LoadPaletteFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, enum PaletteLoadLocation loadLocation, uint32_t offset, uint32_t size) {
    void *nclrBuffer = LoadMemberFromOpenNARC(narc, narcMemberIdx, FALSE, TRUE);
    LoadPaletteWithSrcOffset(nclrBuffer, loadLocation, FALSE, offset, size);
}

void *LoadMemberFromOpenNARC(NARC *narc, uint32_t narcMemberIdx, BOOL compressed, BOOL allocAtEnd) {
    void *data;
    uint32_t fileSize = NARC_GetMemberSize(narc, narcMemberIdx);

    if (compressed || allocAtEnd == TRUE) {
        data = Heap_Alloc(fileSize);
    } else {
        data = Heap_Alloc(fileSize);
    }

    if (data != NULL) {
        NARC_ReadWholeMember(narc, narcMemberIdx, data);

        if (compressed) {
            fileSize = MI_GetUncompressedSize(data);

            void *uncompBuf;
            if (allocAtEnd == FALSE) {
                uncompBuf = Heap_Alloc(fileSize);
            } else {
                uncompBuf = Heap_Alloc(fileSize);
            }

            if (uncompBuf) {
                MI_UncompressLZ8(data, uncompBuf);
                Heap_Free(data);
            }

            data = uncompBuf;
        }
    }

    return data;
}


static uint32_t LoadTilesToBgLayer(void *ncgrBuffer, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size) {
    if (ncgrBuffer != NULL) {
        NNSG2dCharacterData *tiles;

        if (NNS_G2dGetUnpackedBGCharacterData(ncgrBuffer, &tiles)) {
            if (size == 0) {
                size = tiles->szByte;
            }

            Bg_LoadTiles(bgConfig, bgLayer, tiles->pRawData, size, offset);
        }

        Heap_Free(ncgrBuffer);
    }

    return size;
}

static void LoadTilemapToBgLayer(void *nscrBuffer, BgConfig *bgConfig, uint32_t bgLayer, uint32_t offset, uint32_t size) {
    if (nscrBuffer != NULL) {
        NNSG2dScreenData *tilemap;

        if (NNS_G2dGetUnpackedScreenData(nscrBuffer, &tilemap)) {
            if (size == 0) {
                size = tilemap->szByte;
            }

            if (Bg_GetTilemapBuffer(bgConfig, bgLayer) != NULL) {
                Bg_LoadTilemapBuffer(bgConfig, bgLayer, tilemap->rawData, size);
            }

            Bg_CopyTilemapBufferRangeToVRAM(bgConfig, bgLayer, tilemap->rawData, size, offset);
        }

        Heap_Free(nscrBuffer);
    }
}


static uint32_t LoadObjectTiles(void *ncgrBuffer, uint32_t offset, uint32_t size) {
    if (ncgrBuffer != NULL) {
        NNSG2dCharacterData *v1;

        if (NNS_G2dGetUnpackedCharacterData(ncgrBuffer, &v1)) {
            if (size == 0) {
                size = v1->szByte;
            }

            DC_FlushRange(v1->pRawData, size);
            GXS_LoadOBJ(v1->pRawData, offset, size);
        }

        Heap_Free(ncgrBuffer);
    }

    return size;
}

static void (*const sPaletteLoadFuncs[])(const void *, uint32_t, uint32_t) = {
    GXS_LoadBGPltt, GXS_LoadOBJPltt
};

static void LoadPaletteWithSrcOffset(void *nclrBuffer, enum PaletteLoadLocation loadLocation, uint32_t srcOffset, uint32_t offset, uint32_t size) {
    RUNTIME_ASSERT(loadLocation == PAL_LOAD_SUB_BG || loadLocation == PAL_LOAD_SUB_OBJ);

    if (nclrBuffer != NULL) {
        NNSG2dPaletteData *palette;

        if (NNS_G2dGetUnpackedPaletteData(nclrBuffer, &palette)) {
            palette->pRawData = (uint8_t *) palette->pRawData + srcOffset;

            if (size == 0) {
                size = palette->szByte - srcOffset;
            }

            DC_FlushRange(palette->pRawData, size);

            sPaletteLoadFuncs[loadLocation](palette->pRawData, offset, size);
        }

        Heap_Free(nclrBuffer);
    }
}
