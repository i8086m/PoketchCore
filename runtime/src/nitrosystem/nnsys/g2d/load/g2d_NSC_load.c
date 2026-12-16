#include <stdio.h>
#include <string.h>
#include <nitrosystem/nnsys/g2d/load/g2d_NSC_load.h>

BOOL NNS_G2dGetUnpackedScreenData(void *pNscrFile, NNSG2dScreenData **ppScrData) {
    if (pNscrFile == NULL || ppScrData == NULL) {
        return FALSE;
    }

    u8 *bytes = (u8 *) pNscrFile;

    // Verify "RCSN" file header magic (0x4E534352) and "NRCS" block magic (0x5343524E)
    if (memcmp(bytes + 0x00, "RCSN", 4) != 0 || memcmp(bytes + 0x10, "NRCS", 4) != 0) {
        printf("[NNS_G2dGetUnpackedScreenData] Invalid NSCR header!\n");
        return FALSE;
    }

    // NNSG2dScreenData begins right after the 16-byte file header + 8-byte block header (offset 0x18)
    *ppScrData = (NNSG2dScreenData *) (bytes + 0x18);
    return TRUE;
}

