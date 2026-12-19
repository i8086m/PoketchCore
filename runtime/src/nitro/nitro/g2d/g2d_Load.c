#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <nitro/g2d/g2d_Load.h>
#include <assert.h>


#define NNS_G2D_ASSERT(x) assert((x))
#define NNS_G2D_ASSERTMSG(x, y) assert((x))
#define NNS_G2D_NULL_ASSERT(x) assert(NULL != (x))
#define NNS_G2D_MINMAX_ASSERT(x, min, max) assert(((x) >= (min)) && ((x) <= (max)))

#define NNS_G2D_BINBLK_SIG_CHARACTERDATA          (u32)'CHAR'
#define NNS_G2D_BINBLK_SIG_CHAR_POSITION          (u32)'CPOS'
#define NNS_G2D_BINBLK_SIG_PALETTEDATA            (u32)'PLTT'
#define NNS_G2D_BINBLK_SIG_PALETTECOMPINFO        (u32)'PCMP'
#define NNS_G2D_BINBLK_SIG_SCRDATA                (u32)'SCRN'

#define NNS_G2D_BINFILE_SIG_CHARACTERDATA         (u32)'NCGR'
#define NNS_G2D_BINFILE_SIG_CELL                  (u32)'NCER'
#define NNS_G2D_BINFILE_SIG_CELLANIM              (u32)'NANR'
#define NNS_G2D_BINFILE_SIG_MULTICELLANIM         (u32)'NMAR'
#define NNS_G2D_BINFILE_SIG_PALETTEDATA           (u32)'NCLR'
#define NNS_G2D_BINFILE_SIG_PALETTEDATA_OLD       (u32)'NCPR'
#define NNS_G2D_BINFILE_SIG_SCRDATA               (u32)'NSCR'

#define NNS_G2D_BLKSIG_ANIMBANK                   (u32)'ABNK'
#define NNS_G2D_BLKSIG_CELLBANK                   (u32)'CEBK'


#define NNS_G2D_UNPACK_OFFSET_PTR(ptr, baseOffs) (ptr) = (void *)((uintptr_t)(ptr) + (uintptr_t)(baseOffs))


typedef struct NNSG2dBinaryFileHeader {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 dataBlocks;
} NNSG2dBinaryFileHeader;

typedef struct NNSG2dCharacterDataBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dCharacterData characterData;
} NNSG2dCharacterDataBlock;


static BOOL CheckAnimSequenceValidity_(const NNSG2dAnimSequenceData *pSeq) {
    BOOL bHasEffectiveFrame = FALSE;

    for (int i = 0; i < pSeq->numFrames; i++) {
        if (pSeq->pAnmFrameArray[i].frames != 0) {
            bHasEffectiveFrame = TRUE;
        }
    }

    return bHasEffectiveFrame;
}

static NNSG2dCharacterFmt NNSi_G2dGetCharacterFmtType(const u32 characterFmt) {
    return (NNSG2dCharacterFmt) (characterFmt & 0xFF);
}

static void NNS_G2dUnpackBGNCG(NNSG2dCharacterData *pCharData) {
    NNS_G2D_NULL_ASSERT(pCharData);

    pCharData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pCharData->pRawData, pCharData);

    NNS_G2D_MINMAX_ASSERT(pCharData->pixelFmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
    NNS_G2D_MINMAX_ASSERT(pCharData->mappingType, GX_OBJVRAMMODE_CHAR_2D, GX_OBJVRAMMODE_CHAR_1D_256K);
    NNS_G2D_ASSERT(NNSi_G2dGetCharacterFmtType(pCharData->characterFmt) == NNS_G2D_CHARACTER_FMT_CHAR);

    printf("Unpacking NCGR file is successful.\n");
}


static void NNS_G2dUnpackNAN(NNSG2dAnimBankData *pData) {
    NNS_G2D_NULL_ASSERT(pData);

    pData->pSequenceArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pData->pSequenceArrayHead, pData);
    pData->pFrameArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pData->pFrameArrayHead, pData);
    pData->pAnimContents = NNS_G2D_UNPACK_OFFSET_PTR(pData->pAnimContents, pData);

    NNSG2dAnimSequenceData *pSeq = pData->pSequenceArrayHead;
    NNSG2dAnimFrameData *pFrameBase = pData->pFrameArrayHead;
    void *pContentsBase = pData->pAnimContents;

    for (u16 i = 0; i < pData->numSequences; i++) {
        pSeq[i].pAnmFrameArray = NNS_G2D_UNPACK_OFFSET_PTR(pSeq[i].pAnmFrameArray, pFrameBase);

        for (u16 j = 0; j < pSeq[i].numFrames; j++) {
            pSeq[i].pAnmFrameArray[j].pContent = NNS_G2D_UNPACK_OFFSET_PTR(pSeq[i].pAnmFrameArray[j].pContent, pContentsBase);
        }

        NNS_G2D_ASSERTMSG(CheckAnimSequenceValidity_(&pSeq[i]), "An invalid anim-sequence is detected.");
    }

    NNS_G2D_ASSERTMSG(pData->pExtendedData == NULL, "NNS_G2dUnpackNAN resource requires extended data. This is not implemented!");

    /*if (pData->pExtendedData != NULL) {
        pData->pExtendedData = NNS_G2D_UNPACK_OFFSET_PTR(pData->pExtendedData, pData);
        {
            u32 i = 0;
            u32 j = 0;

            NNSG2dUserExDataBlock *pExBlk = (NNSG2dUserExDataBlock *) pData->pExtendedData;
            NNSG2dUserExAnimAttrBank *pAnmExAttrBank = (NNSG2dUserExAnimAttrBank *) (pExBlk + 1);
            pAnmExAttrBank->pAnmSeqAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pAnmExAttrBank->pAnmSeqAttrArray, pAnmExAttrBank);

            for (i = 0; i < pAnmExAttrBank->numSequences; i++) {
                NNSG2dUserExAnimSequenceAttr *pSeqAttr = &pAnmExAttrBank->pAnmSeqAttrArray[i];

                pSeqAttr->pAttr = NNS_G2D_UNPACK_OFFSET_PTR(pSeqAttr->pAttr, pAnmExAttrBank);
                pSeqAttr->pAnmFrmAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pSeqAttr->pAnmFrmAttrArray, pAnmExAttrBank);
                for (j = 0; j < pSeqAttr->numFrames; j++) {
                    NNSG2dUserExAnimFrameAttr *pFrm = &pSeqAttr->pAnmFrmAttrArray[j];
                    pFrm->pAttr = NNS_G2D_UNPACK_OFFSET_PTR(pFrm->pAttr, pAnmExAttrBank);
                }
            }
        }
    }*/

    printf("Unpacking NANR file is successful.\n");
}

static u16 NNS_G2dMakeVersionData(const u8 majorVer, const u8 minorVer) {
    return (u16) ((u16) majorVer << 8 | ((u16) minorVer & 0x00FF));
}


static u16 NNS_G2dGetNumAnimSequence(const NNSG2dAnimBankData *pAnimBank) {
    NNS_G2D_NULL_ASSERT(pAnimBank);
    return pAnimBank->numSequences;
}


static BOOL NNSi_G2dCellBankHasBR(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->cellBankAttr & 0x1;
}

static BOOL NNSi_G2dIsBinFileSignatureValid(const NNSG2dBinaryFileHeader *pBinFile, const u32 binFileSig) {
    if (pBinFile != NULL) {
        if ((pBinFile->signature == binFileSig)) {
            return TRUE;
        }
    }
    return FALSE;
}

static void *GetPtrOamArrayHead_(const NNSG2dCellDataBank *pCellBank) {
    NNS_G2D_NULL_ASSERT(pCellBank);

    if (NNSi_G2dCellBankHasBR(pCellBank)) {
        return (NNSG2dCellDataWithBR *) (pCellBank->pCellDataArrayHead) + pCellBank->numCells;
    }
    return pCellBank->pCellDataArrayHead + pCellBank->numCells;
}

/*
static void NNSi_G2dUnpackUserExCellAttrBank(NNSG2dUserExCellAttrBank *pCellAttrBank) {
    u16 i;

    pCellAttrBank->pCellAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pCellAttrBank->pCellAttrArray, pCellAttrBank);
    for (i = 0; i < pCellAttrBank->numCells; i++) {
        pCellAttrBank->pCellAttrArray[i].pAttr = NNS_G2D_UNPACK_OFFSET_PTR(pCellAttrBank->pCellAttrArray[i].pAttr, pCellAttrBank);
    }
}
*/

static const NNSG2dCellData *NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank *pCellData, const u16 idx) {
    NNS_G2D_NULL_ASSERT(pCellData);

    if (idx >= pCellData->numCells) {
        return nullptr;
    }

    if (NNSi_G2dCellBankHasBR(pCellData)) {
        const NNSG2dCellDataWithBR *pCellBR = (const NNSG2dCellDataWithBR *) (pCellData->pCellDataArrayHead) + idx;
        return &pCellBR->cellData;
    }
    return pCellData->pCellDataArrayHead + idx;
}

/*
static void UnPackExtendedData_ (void * pExData)
{
    NNS_G2D_NULL_ASSERT(pExData);
    {
        NNSG2dUserExDataBlock * pBlk = (NNSG2dUserExDataBlock *)pExData;
        NNSG2dUserExCellAttrBank * pCellAttrBank = (NNSG2dUserExCellAttrBank *)(pBlk + 1);

        NNSi_G2dUnpackUserExCellAttrBank(pCellAttrBank);
    }
}*/

static void NNS_G2dUnpackNCE(NNSG2dCellDataBank *pCellData) {
    NNS_G2D_NULL_ASSERT(pCellData);
    pCellData->pCellDataArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pCellDataArrayHead, pCellData);

    void *pHeadOfOAMData = GetPtrOamArrayHead_(pCellData);

    NNSG2dCellData *pCell = nullptr;
    for (u16 i = 0; i < pCellData->numCells; i++) {
        pCell = (NNSG2dCellData *) (NNS_G2dGetCellDataByIdx(pCellData, i));
        pCell->pOamAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pCell->pOamAttrArray, pHeadOfOAMData);
    }

    if (pCellData->pVramTransferData != NULL) {
        NNSG2dVramTransferData *pVramTsfmData = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pVramTransferData, pCellData);

        pVramTsfmData->pCellTransferDataArray = NNS_G2D_UNPACK_OFFSET_PTR(pVramTsfmData->pCellTransferDataArray, pVramTsfmData);
        pCellData->pVramTransferData = pVramTsfmData;
    }

    NNS_G2D_ASSERTMSG(pCellData->pExtendedData == NULL, "NNS_G2dUnpackNCE resource requires extended data. This is not implemented!");

    /*if (pCellData->pExtendedData != NULL) {
        pCellData->pExtendedData = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pExtendedData, pCellData);
        UnPackExtendedData_(pCellData->pExtendedData);
    }*/

    printf("Unpacking NCER file is successful.\n");
}

static BOOL NNSi_G2dIsBinFileVersionValid(const NNSG2dBinaryFileHeader *pBinFile, const u16 version) {
    if (pBinFile != NULL) {
        if (pBinFile->version >= version) {
            return TRUE;
        }
    }
    return FALSE;
}

static NNSG2dBinaryBlockHeader *NNS_G2dFindBinaryBlock(NNSG2dBinaryFileHeader *pBinFileHeader, const u32 signature) {
    NNS_G2D_NULL_ASSERT(pBinFileHeader);

    auto pCursor = (NNSG2dBinaryBlockHeader *) ((u8 *) pBinFileHeader + pBinFileHeader->headerSize);
    u16 count = 0;
    while (count < pBinFileHeader->dataBlocks) {
        NNS_G2D_NULL_ASSERT(pCursor);

        if (pCursor->kind == signature) {
            return pCursor;
        }
        pCursor = (NNSG2dBinaryBlockHeader *) ((u8 *) pCursor + pCursor->size);
        count++;
    }

    return nullptr;
}


static BOOL GetUnpackedAnimBankImpl_(void *pNanrFile, NNSG2dAnimBankData **ppAnimBank) {
    NNS_G2D_NULL_ASSERT(pNanrFile);
    NNS_G2D_NULL_ASSERT(ppAnimBank);
    NNSG2dBinaryFileHeader *pBinFile = pNanrFile;
    const auto pAnimBankBlk = (NNSG2dAnimBankDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BLKSIG_ANIMBANK);
    if (pAnimBankBlk) {
        NNS_G2dUnpackNAN(&pAnimBankBlk->animBankData);
        *ppAnimBank = &pAnimBankBlk->animBankData;
        return TRUE;
    }

    *ppAnimBank = nullptr;
    return FALSE;
}


static void NNS_G2dUnpackNCG(NNSG2dCharacterData *pCharData) {
    NNS_G2D_NULL_ASSERT(pCharData);

    pCharData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pCharData->pRawData, pCharData);

    NNS_G2D_MINMAX_ASSERT(pCharData->pixelFmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
    NNS_G2D_MINMAX_ASSERT(pCharData->mappingType, GX_OBJVRAMMODE_CHAR_2D, GX_OBJVRAMMODE_CHAR_1D_256K);
    NNS_G2D_MINMAX_ASSERT(NNSi_G2dGetCharacterFmtType(pCharData->characterFmt), NNS_G2D_CHARACTER_FMT_CHAR, NNS_G2D_CHARACTER_FMT_MAX);

    if ((pCharData->characterFmt == NNS_G2D_CHARACTER_FMT_CHAR) && (pCharData->mappingType == GX_OBJVRAMMODE_CHAR_2D)) {
        NNS_G2D_ASSERTMSG((pCharData->pixelFmt == GX_TEXFMT_PLTT16 && pCharData->W == 32) || (pCharData->pixelFmt == GX_TEXFMT_PLTT256 && pCharData->W == 16),
                          "Invalid OBJ character data size for 2D mapping mode.");
    }

    printf("Unpacking NCGR file is successful.\n");
}

static BOOL NNS_G2dIsBinFileValid(const NNSG2dBinaryFileHeader *pBinFile, const u32 binFileSig, const u16 version) {
    if (pBinFile != NULL) {
        return NNSi_G2dIsBinFileSignatureValid(pBinFile, binFileSig) && NNSi_G2dIsBinFileVersionValid(pBinFile, version);
    }
    return FALSE;
}

static void NNS_G2dUnpackNCL(NNSG2dPaletteData *pPlttData) {
    NNS_G2D_NULL_ASSERT(pPlttData);

    pPlttData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pPlttData->pRawData, pPlttData);

    NNS_G2D_MINMAX_ASSERT(pPlttData->fmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
    printf("Unpacking NCLR file is successful.\n");
}


const NNSG2dAnimSequenceData *NNS_G2dGetAnimSequenceByIdx(const NNSG2dAnimBankData *pAnimBank, const u16 idx) {
    NNS_G2D_NULL_ASSERT(pAnimBank);

    if (NNS_G2dGetNumAnimSequence(pAnimBank) > idx) {
        return &pAnimBank->pSequenceArrayHead[idx];
    }

    return nullptr;
}


// NCG (Nintendo Character Graphic). 8x8 Tiles
BOOL NNS_G2dGetUnpackedCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    printf("Loading character data...\n");
    NNS_G2D_NULL_ASSERT(pNcgrFile);
    NNS_G2D_NULL_ASSERT(ppCharData);

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcgrFile, NNS_G2D_BINFILE_SIG_CHARACTERDATA), "Input file signature is invalid for this method.");

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcgrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcgrFile;

    const auto pBinBlk = (NNSG2dCharacterDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
    if (pBinBlk) {
        NNS_G2dUnpackNCG(&pBinBlk->characterData);
        *ppCharData = &pBinBlk->characterData;
        return TRUE;
    }
    *ppCharData = nullptr;
    return FALSE;
}

// NCG_BG (Nintendo Character Graphic for BGs) 8x8 but for backgrounds I guess
BOOL NNS_G2dGetUnpackedBGCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    printf("Loading BG character data...\n");
    NNS_G2D_NULL_ASSERT(pNcgrFile);
    NNS_G2D_NULL_ASSERT(ppCharData);

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcgrFile, NNS_G2D_BINFILE_SIG_CHARACTERDATA), "Input file signature is invalid for this method.");

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcgrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcgrFile;

    const auto pBinBlk = (NNSG2dCharacterDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
    if (pBinBlk) {
        NNS_G2dUnpackBGNCG(&pBinBlk->characterData);
        *ppCharData = &pBinBlk->characterData;
        return TRUE;
    }
    *ppCharData = nullptr;
    return FALSE;
}

// NCE (Nintendo CEll). Cells
BOOL NNS_G2dGetUnpackedCellBank(void *pNcerFile, NNSG2dCellDataBank **ppCellBank) {
    printf("Loading animation cell data...\n");
    NNS_G2D_NULL_ASSERT(pNcerFile);
    NNS_G2D_NULL_ASSERT(ppCellBank);

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcerFile, NNS_G2D_BINFILE_SIG_CELL), "Input file signature is invalid for this method.");

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcerFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcerFile;
    const auto pBinBlk = (NNSG2dCellDataBankBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BLKSIG_CELLBANK);
    if (pBinBlk) {
        NNS_G2dUnpackNCE(&pBinBlk->cellDataBank);
        *ppCellBank = &pBinBlk->cellDataBank;
        return TRUE;
    }
    *ppCellBank = nullptr;
    return FALSE;
}

// NAN (Nintendo ANimation). Gets either a cell or a multiCell animation bank
BOOL NNS_G2dGetUnpackedMCAnimBank(void *pNanrFile, NNSG2dAnimBankData **ppAnimBank) {
    printf("Loading animation bank data...\n");
    NNS_G2D_NULL_ASSERT(pNanrFile);
    NNS_G2D_NULL_ASSERT(ppAnimBank);

    // The poketch system uses NNS_G2dGetUnpackedMCAnimBank to load NANR for some reason
    // The signature check is changed to accept either
    // The underlying implementation is the same for both
    NNS_G2D_ASSERTMSG(
        NNSi_G2dIsBinFileSignatureValid(pNanrFile, NNS_G2D_BINFILE_SIG_MULTICELLANIM) || NNSi_G2dIsBinFileSignatureValid(pNanrFile, NNS_G2D_BINFILE_SIG_CELLANIM
        ), "Input file signature is invalid for this method.");

    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNanrFile, NNS_G2dMakeVersionData(1,0 )), "Input file is obsolete. Please use the new g2dcvtr.exe.");

    return GetUnpackedAnimBankImpl_(pNanrFile, ppAnimBank);
}


// NCL (Nintendo CoLoR). Those are pallettes
BOOL NNS_G2dGetUnpackedPaletteData(void *pNclrFile, NNSG2dPaletteData **ppPltData) {
    printf("Loading palette data...\n");
    NNS_G2D_NULL_ASSERT(pNclrFile);
    NNS_G2D_NULL_ASSERT(ppPltData);

    NNSG2dBinaryFileHeader *pBinFile = pNclrFile;

    NNS_G2D_ASSERTMSG(pBinFile->signature == NNS_G2D_BINFILE_SIG_PALETTEDATA || pBinFile->signature == NNS_G2D_BINFILE_SIG_PALETTEDATA_OLD,
                      "Input file signature is invalid for this method.");
    NNS_G2D_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNclrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");

    const auto pBinBlk = (NNSG2dPaletteDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_PALETTEDATA);
    if (pBinBlk) {
        NNS_G2dUnpackNCL(&pBinBlk->paletteData);
        *ppPltData = &pBinBlk->paletteData;
        return TRUE;
    }
    *ppPltData = nullptr;
    return FALSE;
}

typedef enum NNSG2dColorMode {
    NNS_G2D_SCREENCOLORMODE_16x16,
    NNS_G2D_SCREENCOLORMODE_256x1,
    NNS_G2D_SCREENCOLORMODE_256x16
} NNSG2dColorMode;

typedef enum NNSG2dScreenFormat {
    NNS_G2D_SCREENFORMAT_TEXT,
    NNS_G2D_SCREENFORMAT_AFFINE,
    NNS_G2D_SCREENFORMAT_AFFINEEXT,
    NNS_G2D_SCREENFORMAT_PLTBMP,
    NNS_G2D_SCREENFORMAT_DCBMP
} NNSG2dScreenFormat;


// NSC (Nintendo SCReen). Those are background tilemaps
BOOL NNS_G2dGetUnpackedScreenData(void *pNscrFile, NNSG2dScreenData **ppScrData) {
    printf("Loading screen data...\n");
    NNS_G2D_NULL_ASSERT(pNscrFile);
    NNS_G2D_NULL_ASSERT(ppScrData);
    NNS_G2D_ASSERTMSG(NNS_G2dIsBinFileValid(pNscrFile, NNS_G2D_BINFILE_SIG_SCRDATA, NNS_G2dMakeVersionData(1, 0)),
                      "Input file is obsolete. Please use the new g2dcvtr.exe.");

    NNSG2dBinaryFileHeader *pBinFile = pNscrFile;
    const auto pBinBlk = (NNSG2dScreenDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_SCRDATA);
    if (pBinBlk) {
        *ppScrData = &(pBinBlk->screenData);
        NNS_G2D_NULL_ASSERT((*ppScrData));
        NNS_G2D_ASSERT((*ppScrData)->screenWidth > 0);
        NNS_G2D_ASSERT((*ppScrData)->screenHeight > 0);
        NNS_G2D_ASSERT(((*ppScrData)->screenWidth & 0x7) == 0);
        NNS_G2D_ASSERT(((*ppScrData)->screenHeight & 0x7) == 0);
        NNS_G2D_MINMAX_ASSERT((*ppScrData)->colorMode, NNS_G2D_SCREENCOLORMODE_16x16, NNS_G2D_SCREENCOLORMODE_256x16);
        NNS_G2D_MINMAX_ASSERT((*ppScrData)->screenFormat, NNS_G2D_SCREENFORMAT_TEXT, NNS_G2D_SCREENFORMAT_AFFINEEXT);
        NNS_G2D_ASSERT(((*ppScrData)->screenFormat != NNS_G2D_SCREENFORMAT_AFFINE) || ((*ppScrData)->colorMode == NNS_G2D_SCREENCOLORMODE_256x1));
        NNS_G2D_ASSERT(((*ppScrData)->screenFormat != NNS_G2D_SCREENFORMAT_AFFINEEXT) || ((*ppScrData)->colorMode == NNS_G2D_SCREENCOLORMODE_256x16));

        return TRUE;
    }
    *ppScrData = nullptr;
    return FALSE;
}
