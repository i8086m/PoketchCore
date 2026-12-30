#pragma once

#include <nitro/types.h>


typedef uint32_t NitroOffset;

// L2 Deps

typedef struct NNSG2dCellVramTransferData {
    uint32_t srcDataOffset;
    uint32_t szByte;
} NNSG2dCellVramTransferData;

// L1 Deps

typedef struct NNSG2dCellOAMAttrData {
    uint16_t attr0;
    uint16_t attr1;
    uint16_t attr2;
} NNSG2dCellOAMAttrData;

typedef struct NNSG2dVramTransferData {
    uint32_t szByteMax;
    NNSG2dCellVramTransferData *pCellTransferDataArray;
} NNSG2dVramTransferData;


enum {
    GX_OBJVRAMMODE_CHAR_2D = (0 << 4) | (0 << 20),
    GX_OBJVRAMMODE_CHAR_1D_32K = (1 << 4) | (0 << 20),
    GX_OBJVRAMMODE_CHAR_1D_64K = (1 << 4) | (1 << 20),
    GX_OBJVRAMMODE_CHAR_1D_128K = (1 << 4) | (2 << 20),
    GX_OBJVRAMMODE_CHAR_1D_256K = (1 << 4) | (3 << 20)
};

typedef uint32_t GXOBJVRamModeChar;

enum {
    GX_TEXFMT_NONE = 0,
    GX_TEXFMT_A3I5 = 1,
    GX_TEXFMT_PLTT4 = 2,
    GX_TEXFMT_PLTT16 = 3,
    GX_TEXFMT_PLTT256 = 4,
    GX_TEXFMT_COMP4x4 = 5,
    GX_TEXFMT_A5I3 = 6,
    GX_TEXFMT_DIRECT = 7
}; // from G3
typedef uint32_t GXTexFmt;

enum {
    NNS_G2D_CHARACTERMAPPING_1D_32,
    NNS_G2D_CHARACTERMAPPING_1D_64,
    NNS_G2D_CHARACTERMAPPING_1D_128,
    NNS_G2D_CHARACTERMAPPING_1D_256,
    NNS_G2D_CHARACTERMAPPING_2D,
    NNS_G2D_CHARACTERMAPPING_MAX
};

typedef uint32_t NNSG2dCharacterDataMappingType;


enum {
    NNS_G2D_ANIMATIONPLAYMODE_INVALID = 0x0,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD_LOOP,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP,
    NNS_G2D_ANIMATIONPLAYMODE_MAX
};

typedef uint32_t NNSG2dAnimationPlayMode;

// Mains

typedef struct NNSG2dScreenData {
    uint16_t screenWidth;
    uint16_t screenHeight;
    uint16_t colorMode;
    uint16_t screenFormat;
    uint32_t szByte;
    uint32_t rawData[1];
} NNSG2dScreenData;


typedef struct NNSG2dPaletteData {
    GXTexFmt fmt;
    uint32_t bExtendedPlt; // BOOL
    uint32_t szByte;
    void *pRawData;
} NNSG2dPaletteData;


typedef struct NNSG2dCellData {
    uint16_t numOAMAttrs;
    uint16_t cellAttr;
    NNSG2dCellOAMAttrData *pOamAttrArray;
} NNSG2dCellData;


typedef struct NNSG2dCellDataBank {
    uint16_t numCells;
    uint16_t cellBankAttr;
    NNSG2dCellData *pCellDataArrayHead;
    NNSG2dCharacterDataMappingType mappingMode;
    NNSG2dVramTransferData *pVramTransferData;
    void *pStringBank;
    void *pExtendedData;
} NNSG2dCellDataBank;


typedef struct NNSG2dAnimFrameData {
    void *pContent;
    uint16_t frames;
    uint16_t pad16;
} NNSG2dAnimFrameData;


typedef struct NNSG2dAnimSequenceData {
    uint16_t numFrames;
    uint16_t loopStartFrameIdx;
    uint32_t animType;
    NNSG2dAnimationPlayMode playMode;
    NNSG2dAnimFrameData *pAnmFrameArray;
} NNSG2dAnimSequenceData;


typedef struct NNSG2dAnimBankData {
    uint16_t numSequences;
    uint16_t numTotalFrames;
    NNSG2dAnimSequenceData *pSequenceArrayHead;
    NNSG2dAnimFrameData *pFrameArrayHead;
    void *pAnimContents;
    void *pStringBank;
    void *pExtendedData;
} NNSG2dAnimBankData;


typedef struct NNSG2dPaletteCompressInfo {
    uint16_t numPalette;
    uint16_t pad16;
    void *pPlttIdxTbl;
} NNSG2dPaletteCompressInfo;


typedef struct NNSG2dCharacterData {
    uint16_t H;
    uint16_t W;
    GXTexFmt pixelFmt;
    GXOBJVRamModeChar mappingType;
    uint32_t characterFmt;
    uint32_t szByte;
    void *pRawData;
} NNSG2dCharacterData;


// Loader deps

typedef struct NNSG2dCellBoundingRectS16 {
    int16_t maxX;
    int16_t maxY;
    int16_t minX;
    int16_t minY;
} NNSG2dCellBoundingRectS16;

typedef struct NNSG2dCellDataWithBR {
    NNSG2dCellData cellData;
    NNSG2dCellBoundingRectS16 boundingRect;
} NNSG2dCellDataWithBR;

enum {
    NNS_G2D_CHARACTER_FMT_CHAR,
    NNS_G2D_CHARACTER_FMT_BMP,
    NNS_G2D_CHARACTER_FMT_MAX
};

typedef uint32_t NNSG2dCharacterFmt;

typedef struct NNSG2dBinaryBlockHeader {
    uint32_t kind;
    uint32_t size;
} NNSG2dBinaryBlockHeader;

typedef struct NNSG2dCellDataBankBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dCellDataBank cellDataBank;
} NNSG2dCellDataBankBlock;


typedef struct NNSG2dAnimBankDataBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dAnimBankData animBankData;
} NNSG2dAnimBankDataBlock;

typedef struct NNSG2dPaletteDataBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dPaletteData paletteData;
} NNSG2dPaletteDataBlock;

typedef struct NNSG2dScreenDataBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dScreenData screenData;
} NNSG2dScreenDataBlock;
