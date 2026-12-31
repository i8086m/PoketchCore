#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <nitro/g2d/g2d_Load.h>


#define NNS_G2D_BINBLK_SIG_CHARACTERDATA          (uint32_t)'CHAR'
#define NNS_G2D_BINBLK_SIG_CHAR_POSITION          (uint32_t)'CPOS'
#define NNS_G2D_BINBLK_SIG_PALETTEDATA            (uint32_t)'PLTT'
#define NNS_G2D_BINBLK_SIG_PALETTECOMPINFO        (uint32_t)'PCMP'
#define NNS_G2D_BINBLK_SIG_SCRDATA                (uint32_t)'SCRN'

#define NNS_G2D_BINFILE_SIG_CHARACTERDATA         (uint32_t)'NCGR'
#define NNS_G2D_BINFILE_SIG_CELL                  (uint32_t)'NCER'
#define NNS_G2D_BINFILE_SIG_CELLANIM              (uint32_t)'NANR'
#define NNS_G2D_BINFILE_SIG_MULTICELLANIM         (uint32_t)'NMAR'
#define NNS_G2D_BINFILE_SIG_PALETTEDATA           (uint32_t)'NCLR'
#define NNS_G2D_BINFILE_SIG_PALETTEDATA_OLD       (uint32_t)'NCPR'
#define NNS_G2D_BINFILE_SIG_SCRDATA               (uint32_t)'NSCR'

#define NNS_G2D_BLKSIG_ANIMBANK                   (uint32_t)'ABNK'
#define NNS_G2D_BLKSIG_CELLBANK                   (uint32_t)'CEBK'


#define NNS_G2D_UNPACK_OFFSET_PTR(ptr, baseOffs) (ptr) = (void *)((uintptr_t)(ptr) + (uintptr_t)(baseOffs))


typedef struct NNSG2dBinaryFileHeader {
    uint32_t signature;
    uint16_t byteOrder;
    uint16_t version;
    uint32_t fileSize;
    uint16_t headerSize;
    uint16_t dataBlocks;
} NNSG2dBinaryFileHeader;

typedef struct NNSG2dCharacterDataBlock {
    NNSG2dBinaryBlockHeader blockHeader;
    NNSG2dCharacterData characterData;
} NNSG2dCharacterDataBlock;


static bool CheckAnimSequenceValidity_(const NNSG2dAnimSequenceData *pSeq) {
    bool bHasEffectiveFrame = false;

    for (int i = 0; i < pSeq->numFrames; i++) {
        if (pSeq->pAnmFrameArray[i].frames != 0) {
            bHasEffectiveFrame = true;
        }
    }

    return bHasEffectiveFrame;
}

static NNSG2dCharacterFmt NNSi_G2dGetCharacterFmtType(const uint32_t characterFmt) {
    return characterFmt & 0xFF;
}

static void NNS_G2dUnpackBGNCG(NNSG2dCharacterData *pCharData) {
    RUNTIME_NULL_ASSERT(pCharData);

    pCharData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pCharData->pRawData, pCharData);

    RUNTIME_MINMAX_ASSERT(pCharData->pixelFmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
    RUNTIME_MINMAX_ASSERT(pCharData->mappingType, GX_OBJVRAMMODE_CHAR_2D, GX_OBJVRAMMODE_CHAR_1D_256K);
    RUNTIME_ASSERT(NNSi_G2dGetCharacterFmtType(pCharData->characterFmt) == NNS_G2D_CHARACTER_FMT_CHAR);
}


static void NNS_G2dUnpackNAN(NNSG2dAnimBankData *pData) {
    RUNTIME_NULL_ASSERT(pData);

    pData->pSequenceArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pData->pSequenceArrayHead, pData);
    pData->pFrameArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pData->pFrameArrayHead, pData);
    pData->pAnimContents = NNS_G2D_UNPACK_OFFSET_PTR(pData->pAnimContents, pData);

    NNSG2dAnimSequenceData *pSeq = pData->pSequenceArrayHead;
    NNSG2dAnimFrameData *pFrameBase = pData->pFrameArrayHead;
    void *pContentsBase = pData->pAnimContents;

    for (uint16_t i = 0; i < pData->numSequences; i++) {
        pSeq[i].pAnmFrameArray = NNS_G2D_UNPACK_OFFSET_PTR(pSeq[i].pAnmFrameArray, pFrameBase);

        for (uint16_t j = 0; j < pSeq[i].numFrames; j++) {
            pSeq[i].pAnmFrameArray[j].pContent = NNS_G2D_UNPACK_OFFSET_PTR(pSeq[i].pAnmFrameArray[j].pContent, pContentsBase);
        }

        RUNTIME_ASSERTMSG(CheckAnimSequenceValidity_(&pSeq[i]), "An invalid anim-sequence is detected.");
    }

    RUNTIME_ASSERTMSG(pData->pExtendedData == nullptr, "NNS_G2dUnpackNAN resource requires extended data. This is not implemented!");

    /*if (pData->pExtendedData != nullptr) {
        pData->pExtendedData = NNS_G2D_UNPACK_OFFSET_PTR(pData->pExtendedData, pData);
        {
            uint32_t i = 0;
            uint32_t j = 0;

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
}

static uint16_t NNS_G2dMakeVersionData(const uint8_t majorVer, const uint8_t minorVer) {
    return (uint16_t) ((uint16_t) majorVer << 8 | ((uint16_t) minorVer & 0x00FF));
}


static uint16_t NNS_G2dGetNumAnimSequence(const NNSG2dAnimBankData *pAnimBank) {
    RUNTIME_NULL_ASSERT(pAnimBank);
    return pAnimBank->numSequences;
}


static bool NNSi_G2dCellBankHasBR(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->cellBankAttr & 0x1;
}

static bool NNSi_G2dIsBinFileSignatureValid(const NNSG2dBinaryFileHeader *pBinFile, const uint32_t binFileSig) {
    if (pBinFile != nullptr) {
        if ((pBinFile->signature == binFileSig)) {
            return true;
        }
    }
    return false;
}

static void *GetPtrOamArrayHead_(const NNSG2dCellDataBank *pCellBank) {
    RUNTIME_NULL_ASSERT(pCellBank);

    if (NNSi_G2dCellBankHasBR(pCellBank)) {
        return (NNSG2dCellDataWithBR *) (pCellBank->pCellDataArrayHead) + pCellBank->numCells;
    }
    return pCellBank->pCellDataArrayHead + pCellBank->numCells;
}

/*
static void NNSi_G2dUnpackUserExCellAttrBank(NNSG2dUserExCellAttrBank *pCellAttrBank) {
    uint16_t i;

    pCellAttrBank->pCellAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pCellAttrBank->pCellAttrArray, pCellAttrBank);
    for (i = 0; i < pCellAttrBank->numCells; i++) {
        pCellAttrBank->pCellAttrArray[i].pAttr = NNS_G2D_UNPACK_OFFSET_PTR(pCellAttrBank->pCellAttrArray[i].pAttr, pCellAttrBank);
    }
}
*/

static const NNSG2dCellData *NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank *pCellData, const uint16_t idx) {
    RUNTIME_NULL_ASSERT(pCellData);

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
    RUNTIME_NULL_ASSERT(pExData);
    {
        NNSG2dUserExDataBlock * pBlk = (NNSG2dUserExDataBlock *)pExData;
        NNSG2dUserExCellAttrBank * pCellAttrBank = (NNSG2dUserExCellAttrBank *)(pBlk + 1);

        NNSi_G2dUnpackUserExCellAttrBank(pCellAttrBank);
    }
}*/

static void NNS_G2dUnpackNCE(NNSG2dCellDataBank *pCellData) {
    RUNTIME_NULL_ASSERT(pCellData);
    pCellData->pCellDataArrayHead = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pCellDataArrayHead, pCellData);

    void *pHeadOfOAMData = GetPtrOamArrayHead_(pCellData);

    NNSG2dCellData *pCell = nullptr;
    for (uint16_t i = 0; i < pCellData->numCells; i++) {
        pCell = (NNSG2dCellData *) (NNS_G2dGetCellDataByIdx(pCellData, i));
        pCell->pOamAttrArray = NNS_G2D_UNPACK_OFFSET_PTR(pCell->pOamAttrArray, pHeadOfOAMData);
    }

    if (pCellData->pVramTransferData != nullptr) {
        NNSG2dVramTransferData *pVramTsfmData = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pVramTransferData, pCellData);

        pVramTsfmData->pCellTransferDataArray = NNS_G2D_UNPACK_OFFSET_PTR(pVramTsfmData->pCellTransferDataArray, pVramTsfmData);
        pCellData->pVramTransferData = pVramTsfmData;
    }

    RUNTIME_ASSERTMSG(pCellData->pExtendedData == nullptr, "NNS_G2dUnpackNCE resource requires extended data. This is not implemented!");

    /*if (pCellData->pExtendedData != nullptr) {
        pCellData->pExtendedData = NNS_G2D_UNPACK_OFFSET_PTR(pCellData->pExtendedData, pCellData);
        UnPackExtendedData_(pCellData->pExtendedData);
    }*/
}

static bool NNSi_G2dIsBinFileVersionValid(const NNSG2dBinaryFileHeader *pBinFile, const uint16_t version) {
    if (pBinFile != nullptr) {
        if (pBinFile->version >= version) {
            return true;
        }
    }
    return false;
}

static NNSG2dBinaryBlockHeader *NNS_G2dFindBinaryBlock(NNSG2dBinaryFileHeader *pBinFileHeader, const uint32_t signature) {
    RUNTIME_NULL_ASSERT(pBinFileHeader);

    NNSG2dBinaryBlockHeader *pCursor = (NNSG2dBinaryBlockHeader *) ((uint8_t *) pBinFileHeader + pBinFileHeader->headerSize);
    uint16_t count = 0;
    while (count < pBinFileHeader->dataBlocks) {
        RUNTIME_NULL_ASSERT(pCursor);

        if (pCursor->kind == signature) {
            return pCursor;
        }
        pCursor = (NNSG2dBinaryBlockHeader *) ((uint8_t *) pCursor + pCursor->size);
        count++;
    }

    return nullptr;
}


static bool GetUnpackedAnimBankImpl_(void *pNanrFile, NNSG2dAnimBankData **ppAnimBank) {
    RUNTIME_NULL_ASSERT(pNanrFile);
    RUNTIME_NULL_ASSERT(ppAnimBank);
    NNSG2dBinaryFileHeader *pBinFile = pNanrFile;
    NNSG2dAnimBankDataBlock *pAnimBankBlk = (NNSG2dAnimBankDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BLKSIG_ANIMBANK);
    if (pAnimBankBlk) {
        NNS_G2dUnpackNAN(&pAnimBankBlk->animBankData);
        *ppAnimBank = &pAnimBankBlk->animBankData;
        return true;
    }

    *ppAnimBank = nullptr;
    return false;
}


static void NNS_G2dUnpackNCG(NNSG2dCharacterData *pCharData) {
    RUNTIME_NULL_ASSERT(pCharData);

    pCharData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pCharData->pRawData, pCharData);

    RUNTIME_MINMAX_ASSERT(pCharData->pixelFmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
    RUNTIME_MINMAX_ASSERT(pCharData->mappingType, GX_OBJVRAMMODE_CHAR_2D, GX_OBJVRAMMODE_CHAR_1D_256K);
    RUNTIME_MINMAX_ASSERT(NNSi_G2dGetCharacterFmtType(pCharData->characterFmt), NNS_G2D_CHARACTER_FMT_CHAR, NNS_G2D_CHARACTER_FMT_MAX);

    if ((pCharData->characterFmt == NNS_G2D_CHARACTER_FMT_CHAR) && (pCharData->mappingType == GX_OBJVRAMMODE_CHAR_2D)) {
        RUNTIME_ASSERTMSG((pCharData->pixelFmt == GX_TEXFMT_PLTT16 && pCharData->W == 32) || (pCharData->pixelFmt == GX_TEXFMT_PLTT256 && pCharData->W == 16),
                          "Invalid OBJ character data size for 2D mapping mode.");
    }
}

static bool NNS_G2dIsBinFileValid(const NNSG2dBinaryFileHeader *pBinFile, const uint32_t binFileSig, const uint16_t version) {
    if (pBinFile != nullptr) {
        return NNSi_G2dIsBinFileSignatureValid(pBinFile, binFileSig) && NNSi_G2dIsBinFileVersionValid(pBinFile, version);
    }
    return false;
}

static void NNS_G2dUnpackNCL(NNSG2dPaletteData *pPlttData) {
    RUNTIME_NULL_ASSERT(pPlttData);

    pPlttData->pRawData = NNS_G2D_UNPACK_OFFSET_PTR(pPlttData->pRawData, pPlttData);

    RUNTIME_MINMAX_ASSERT(pPlttData->fmt, GX_TEXFMT_PLTT16, GX_TEXFMT_PLTT256);
}


const NNSG2dAnimSequenceData *NNS_G2dGetAnimSequenceByIdx(const NNSG2dAnimBankData *pAnimBank, const uint16_t idx) {
    RUNTIME_NULL_ASSERT(pAnimBank);

    if (NNS_G2dGetNumAnimSequence(pAnimBank) > idx) {
        return &pAnimBank->pSequenceArrayHead[idx];
    }

    return nullptr;
}


// NCG (Nintendo Character Graphic). 8x8 Tiles
bool NNS_G2dGetUnpackedCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    RUNTIME_NULL_ASSERT(pNcgrFile);
    RUNTIME_NULL_ASSERT(ppCharData);

    if (!NNSi_G2dIsBinFileSignatureValid(pNcgrFile, NNS_G2D_BINFILE_SIG_CHARACTERDATA)) {
        __builtin_trap();
    }

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcgrFile, NNS_G2D_BINFILE_SIG_CHARACTERDATA), "Input file signature is invalid for this method.");

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcgrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcgrFile;

    NNSG2dCharacterDataBlock *pBinBlk = (NNSG2dCharacterDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
    if (pBinBlk) {
        NNS_G2dUnpackNCG(&pBinBlk->characterData);
        *ppCharData = &pBinBlk->characterData;
        return true;
    }
    *ppCharData = nullptr;
    return false;
}

// NCG_BG (Nintendo Character Graphic for BGs) 8x8 but for backgrounds I guess
bool NNS_G2dGetUnpackedBGCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    RUNTIME_NULL_ASSERT(pNcgrFile);
    RUNTIME_NULL_ASSERT(ppCharData);

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcgrFile, NNS_G2D_BINFILE_SIG_CHARACTERDATA), "Input file signature is invalid for this method.");

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcgrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcgrFile;

    NNSG2dCharacterDataBlock *pBinBlk = (NNSG2dCharacterDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_CHARACTERDATA);
    if (pBinBlk) {
        NNS_G2dUnpackBGNCG(&pBinBlk->characterData);
        *ppCharData = &pBinBlk->characterData;
        return true;
    }
    *ppCharData = nullptr;
    return false;
}

// NCE (Nintendo CEll). Cells
bool NNS_G2dGetUnpackedCellBank(void *pNcerFile, NNSG2dCellDataBank **ppCellBank) {
    RUNTIME_NULL_ASSERT(pNcerFile);
    RUNTIME_NULL_ASSERT(ppCellBank);

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileSignatureValid(pNcerFile, NNS_G2D_BINFILE_SIG_CELL), "Input file signature is invalid for this method.");

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNcerFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");


    NNSG2dBinaryFileHeader *pBinFile = pNcerFile;
    NNSG2dCellDataBankBlock *pBinBlk = (NNSG2dCellDataBankBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BLKSIG_CELLBANK);
    if (pBinBlk) {
        NNS_G2dUnpackNCE(&pBinBlk->cellDataBank);
        *ppCellBank = &pBinBlk->cellDataBank;
        return true;
    }
    *ppCellBank = nullptr;
    return false;
}

// NAN (Nintendo ANimation). Gets either a cell or a multiCell animation bank
bool NNS_G2dGetUnpackedMCAnimBank(void *pNanrFile, NNSG2dAnimBankData **ppAnimBank) {
    RUNTIME_NULL_ASSERT(pNanrFile);
    RUNTIME_NULL_ASSERT(ppAnimBank);

    // The poketch system uses NNS_G2dGetUnpackedMCAnimBank to load NANR for some reason
    // The signature check is changed to accept either
    // The underlying implementation is the same for both
    RUNTIME_ASSERTMSG(
        NNSi_G2dIsBinFileSignatureValid(pNanrFile, NNS_G2D_BINFILE_SIG_MULTICELLANIM) || NNSi_G2dIsBinFileSignatureValid(pNanrFile, NNS_G2D_BINFILE_SIG_CELLANIM
        ), "Input file signature is invalid for this method.");

    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNanrFile, NNS_G2dMakeVersionData(1,0 )), "Input file is obsolete. Please use the new g2dcvtr.exe.");

    return GetUnpackedAnimBankImpl_(pNanrFile, ppAnimBank);
}


// NCL (Nintendo CoLoR). Those are pallettes
bool NNS_G2dGetUnpackedPaletteData(void *pNclrFile, NNSG2dPaletteData **ppPltData) {
    RUNTIME_NULL_ASSERT(pNclrFile);
    RUNTIME_NULL_ASSERT(ppPltData);

    NNSG2dBinaryFileHeader *pBinFile = pNclrFile;

    RUNTIME_ASSERTMSG(pBinFile->signature == NNS_G2D_BINFILE_SIG_PALETTEDATA || pBinFile->signature == NNS_G2D_BINFILE_SIG_PALETTEDATA_OLD,
                      "Input file signature is invalid for this method.");
    RUNTIME_ASSERTMSG(NNSi_G2dIsBinFileVersionValid(pNclrFile, NNS_G2dMakeVersionData(1, 0)), "Input file is obsolete. Please use the new g2dcvtr.exe.");

    NNSG2dPaletteDataBlock *pBinBlk = (NNSG2dPaletteDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_PALETTEDATA);
    if (pBinBlk) {
        NNS_G2dUnpackNCL(&pBinBlk->paletteData);
        *ppPltData = &pBinBlk->paletteData;
        return true;
    }
    *ppPltData = nullptr;
    return false;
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
bool NNS_G2dGetUnpackedScreenData(void *pNscrFile, NNSG2dScreenData **ppScrData) {
    RUNTIME_NULL_ASSERT(pNscrFile);
    RUNTIME_NULL_ASSERT(ppScrData);
    RUNTIME_ASSERTMSG(NNS_G2dIsBinFileValid(pNscrFile, NNS_G2D_BINFILE_SIG_SCRDATA, NNS_G2dMakeVersionData(1, 0)),
                      "Input file is obsolete. Please use the new g2dcvtr.exe.");

    NNSG2dBinaryFileHeader *pBinFile = pNscrFile;
    NNSG2dScreenDataBlock *pBinBlk = (NNSG2dScreenDataBlock *) NNS_G2dFindBinaryBlock(pBinFile, NNS_G2D_BINBLK_SIG_SCRDATA);
    if (pBinBlk) {
        *ppScrData = &(pBinBlk->screenData);
        RUNTIME_NULL_ASSERT((*ppScrData));
        RUNTIME_ASSERT((*ppScrData)->screenWidth > 0);
        RUNTIME_ASSERT((*ppScrData)->screenHeight > 0);
        RUNTIME_ASSERT(((*ppScrData)->screenWidth & 0x7) == 0);
        RUNTIME_ASSERT(((*ppScrData)->screenHeight & 0x7) == 0);
        RUNTIME_MINMAX_ASSERT((*ppScrData)->colorMode, NNS_G2D_SCREENCOLORMODE_16x16, NNS_G2D_SCREENCOLORMODE_256x16);
        RUNTIME_MINMAX_ASSERT((*ppScrData)->screenFormat, NNS_G2D_SCREENFORMAT_TEXT, NNS_G2D_SCREENFORMAT_AFFINEEXT);
        RUNTIME_ASSERT(((*ppScrData)->screenFormat != NNS_G2D_SCREENFORMAT_AFFINE) || ((*ppScrData)->colorMode == NNS_G2D_SCREENCOLORMODE_256x1));
        RUNTIME_ASSERT(((*ppScrData)->screenFormat != NNS_G2D_SCREENFORMAT_AFFINEEXT) || ((*ppScrData)->colorMode == NNS_G2D_SCREENCOLORMODE_256x16));

        return true;
    }
    *ppScrData = nullptr;
    return false;
}
