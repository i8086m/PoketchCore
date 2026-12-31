#include "platinum/narc.h"

#include "nitro/nitro.h"
#include <stdio.h>
#include <string.h>

#include "platinum/heap.h"

// Mapping of NARC indices to filesystem paths.
static const char *sNarcPaths[] = {
    [NARC_INDEX_GRAPHIC__POKETCH] = "res/graphics/poketch.narc",
    [NARC_INDEX_GRAPHIC__PL_FONT] = "res/fonts/pl_font.narc",
    [NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON] = "res/pokemon/pl_poke_icon.narc",
};


static void ReadFromNarcMemberByPathAndIndex(void *dest, const char *path, int memberIndex, int offset, int bytesToRead) {
    FSFile file;
    uint32_t btafStart = 0;
    uint32_t btnfStart = 0;
    uint32_t gmifStart = 0;
    uint32_t chunkSize = 0;
    uint32_t fileStart = 0;
    uint32_t fileEnd = 0;
    uint16_t fileCount = 0;

    FS_InitFile(&file);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, 12, FS_SEEK_SET);
    FS_ReadFile(&file, &btafStart, 2);

    btnfStart = btafStart;

    FS_SeekFile(&file, btnfStart + 4, FS_SEEK_SET);
    FS_ReadFile(&file, &btafStart, 4);
    FS_ReadFile(&file, &fileCount, 2);

    GF_ASSERT(fileCount > memberIndex);

    gmifStart = btnfStart + btafStart;

    FS_SeekFile(&file, gmifStart + 4, FS_SEEK_SET);
    FS_ReadFile(&file, &btafStart, 4);

    chunkSize = gmifStart + btafStart;

    FS_SeekFile(&file, btnfStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&file, &fileStart, 4);
    FS_ReadFile(&file, &fileEnd, 4);
    FS_SeekFile(&file, chunkSize + 8 + fileStart + offset, FS_SEEK_SET);

    if (bytesToRead) {
        btafStart = bytesToRead;
    } else {
        btafStart = fileEnd - fileStart;
    }

    GF_ASSERT(btafStart != 0);

    FS_ReadFile(&file, dest, btafStart);
    FS_CloseFile(&file);
}

void NARC_ReadWholeMemberByIndexPair(void *dest, enum NarcID narcID, int memberIndex) {
    ReadFromNarcMemberByPathAndIndex(dest, sNarcPaths[narcID], memberIndex, 0, 0);
}

uint32_t NARC_GetMemberSizeByIndexPair(enum NarcID narcID, int memberIndex) {
    FSFile file;
    uint32_t chunkSize = 0;
    uint32_t btafStart = 0;
    uint32_t btnfStart = 0;
    uint32_t gmifStart = 0;
    uint32_t fileStart = 0;
    uint32_t fileEnd = 0;
    uint16_t fileCount = 0;

    FS_InitFile(&file);
    FS_OpenFile(&file, sNarcPaths[narcID]);
    FS_SeekFile(&file, 12, FS_SEEK_SET);
    FS_ReadFile(&file, &chunkSize, 2);

    btafStart = chunkSize;

    FS_SeekFile(&file, btafStart + 4, FS_SEEK_SET);
    FS_ReadFile(&file, &chunkSize, 4);
    FS_ReadFile(&file, &fileCount, 2);

    GF_ASSERT(fileCount > memberIndex);

    btnfStart = btafStart + chunkSize;

    FS_SeekFile(&file, btnfStart + 4, FS_SEEK_SET);
    FS_ReadFile(&file, &chunkSize, 4);

    gmifStart = btnfStart + chunkSize;

    FS_SeekFile(&file, btafStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&file, &fileStart, 4);
    FS_ReadFile(&file, &fileEnd, 4);
    FS_SeekFile(&file, gmifStart + 8 + fileStart, FS_SEEK_SET);

    chunkSize = fileEnd - fileStart;

    GF_ASSERT(chunkSize != 0);
    // Bug: file is never closed!

    return chunkSize;
}

NARC *NARC_ctor(enum NarcID narcID) {
    NARC *narc = Heap_Alloc(sizeof(NARC));

    if (narc) {
        uint32_t chunkSize;

        narc->fatbStart = 0;

        FS_InitFile(&narc->file);
        FS_OpenFile(&narc->file, sNarcPaths[narcID]);
        FS_SeekFile(&narc->file, 12, FS_SEEK_SET);
        FS_ReadFile(&narc->file, &(narc->fatbStart), 2);
        FS_SeekFile(&narc->file, narc->fatbStart + 4, FS_SEEK_SET);
        FS_ReadFile(&narc->file, &chunkSize, 4);
        FS_ReadFile(&narc->file, &(narc->numFiles), 2);

        uint32_t btnfStart = narc->fatbStart + chunkSize;

        FS_SeekFile(&narc->file, btnfStart + 4, FS_SEEK_SET);
        FS_ReadFile(&narc->file, &chunkSize, 4);

        narc->fimgStart = btnfStart + chunkSize;
    }

    return narc;
}

void NARC_dtor(NARC *narc) {
    FS_CloseFile(&(narc->file));
    Heap_Free(narc);
}

void *NARC_AllocAndReadWholeMember(NARC *narc, uint32_t memberIndex) {
    uint32_t fileStart;
    uint32_t fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart, FS_SEEK_SET);

    void *dest = Heap_Alloc(fileEnd - fileStart);

    if (dest) {
        FS_ReadFile(&narc->file, dest, fileEnd - fileStart);
    }

    return dest;
}

void NARC_ReadWholeMember(NARC *narc, uint32_t memberIndex, void *dest) {
    uint32_t fileStart;
    uint32_t fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart, FS_SEEK_SET);
    FS_ReadFile(&narc->file, dest, fileEnd - fileStart);
}

uint32_t NARC_GetMemberSize(NARC *narc, uint32_t memberIndex) {
    uint32_t fileStart;
    uint32_t fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);

    return fileEnd - fileStart;
}

void NARC_ReadFromMember(NARC *narc, uint32_t memberIndex, uint32_t offset, uint32_t bytesToRead, void *dest) {
    uint32_t fileStart;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart + offset, FS_SEEK_SET);
    FS_ReadFile(&narc->file, dest, bytesToRead);
}

void NARC_ReadFile(NARC *narc, uint32_t bytesToRead, void *dest) {
    FS_ReadFile(&narc->file, dest, bytesToRead);
}

void NARC_Seek(NARC *narc, uint32_t offset) {
    FS_SeekFile(&narc->file, offset, FS_SEEK_CUR);
}

uint16_t NARC_GetFileCount(NARC *narc) {
    return narc->numFiles;
}
