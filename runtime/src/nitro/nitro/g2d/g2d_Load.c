#include <stdio.h>
#include <string.h>
#include <nitro/g2d/g2d_Load.h>


const NNSG2dAnimSequenceData *NNS_G2dGetAnimSequenceByIdx(const NNSG2dAnimBankData *pAnimBank, u16 idx) {
    return nullptr;
}

BOOL NNS_G2dGetUnpackedBGCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    printf("NNS_G2dGetUnpackedBGCharacterData called. Not implemented!\n");
    return FALSE;
}

BOOL NNS_G2dGetUnpackedCellBank(void *pNcerFile, NNSG2dCellDataBank **ppCellBank) {
    printf("NNS_G2dGetUnpackedCellBank called. Not implemented!\n");
    return FALSE;
}

BOOL NNS_G2dGetUnpackedCharacterData(void *pNcgrFile, NNSG2dCharacterData **ppCharData) {
    printf("NNS_G2dGetUnpackedCharacterData called. Not implemented!\n");
    return FALSE;
}

BOOL NNS_G2dGetUnpackedMCAnimBank(void *pNanrFile, NNSG2dAnimBankData **ppAnimBank) {
    printf("NNS_G2dGetUnpackedMCAnimBank called. Not implemented!\n");
    return FALSE;
}

BOOL NNS_G2dGetUnpackedPaletteData(void *pNclrFile, NNSG2dPaletteData **ppPltData) {
    printf("NNS_G2dGetUnpackedPaletteData called. Not implemented!\n");
    return FALSE;
}

BOOL NNS_G2dGetUnpackedScreenData(void *pNscrFile, NNSG2dScreenData **ppScrData) {
    if (pNscrFile == NULL || ppScrData == NULL) {
        return FALSE;
    }

    u8 *bytes = (u8 *) pNscrFile;

    // Verify "RCSN" file header magic (0x4E534352) and "NRCS" block magic (0x5343524E)
    if (memcmp(bytes + 0x00, "RCSN", 4) != 0 || memcmp(bytes + 0x10, "NRCS", 4) != 0) {
        printf("NNS_G2dGetUnpackedScreenData warning: invalid NSCR header!\n");
        return FALSE;
    }

    // NNSG2dScreenData begins right after the 16-byte file header + 8-byte block header (offset 0x18)
    *ppScrData = (NNSG2dScreenData *) (bytes + 0x18);
    return TRUE;
}
