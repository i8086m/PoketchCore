#include "narc.h"

#include <nitro.h>
#include <stdio.h>
#include <string.h>

#include "heap.h"

// Mapping of NARC indices to filesystem paths.
static const char *sNarcPaths[] = {
    [NARC_INDEX_GRAPHIC__POKETCH] = "poketch.narc",
    [NARC_INDEX_GRAPHIC__PL_FONT] = "pl_font.narc",
    [NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON] = "pl_poke_icon.narc",
};


static void ReadFromNarcMemberByPathAndIndex(void *dest, const char *path, int memberIndex, int offset, int bytesToRead) {
    FSFile file;
    u32 btafStart = 0;
    u32 btnfStart = 0;
    u32 gmifStart = 0;
    u32 chunkSize = 0;
    u32 fileStart = 0;
    u32 fileEnd = 0;
    u16 fileCount = 0;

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

u32 NARC_GetMemberSizeByIndexPair(enum NarcID narcID, int memberIndex) {
    FSFile file;
    u32 chunkSize = 0;
    u32 btafStart = 0;
    u32 btnfStart = 0;
    u32 gmifStart = 0;
    u32 fileStart = 0;
    u32 fileEnd = 0;
    u16 fileCount = 0;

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

NARC *NARC_ctor(enum NarcID narcID, enum HeapID heapID) {
    NARC *narc = Heap_Alloc(heapID, sizeof(NARC));

    if (narc) {
        u32 chunkSize;

        narc->fatbStart = 0;

        FS_InitFile(&narc->file);
        FS_OpenFile(&narc->file, sNarcPaths[narcID]);
        FS_SeekFile(&narc->file, 12, FS_SEEK_SET);
        FS_ReadFile(&narc->file, &(narc->fatbStart), 2);
        FS_SeekFile(&narc->file, narc->fatbStart + 4, FS_SEEK_SET);
        FS_ReadFile(&narc->file, &chunkSize, 4);
        FS_ReadFile(&narc->file, &(narc->numFiles), 2);

        u32 btnfStart = narc->fatbStart + chunkSize;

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

void *NARC_AllocAndReadWholeMember(NARC *narc, u32 memberIndex, enum HeapID heapID) {
    u32 fileStart;
    u32 fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart, FS_SEEK_SET);

    void *dest = Heap_Alloc(heapID, fileEnd - fileStart);

    if (dest) {
        FS_ReadFile(&narc->file, dest, fileEnd - fileStart);
    }

    return dest;
}

void NARC_ReadWholeMember(NARC *narc, u32 memberIndex, void *dest) {
    u32 fileStart;
    u32 fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart, FS_SEEK_SET);
    FS_ReadFile(&narc->file, dest, fileEnd - fileStart);
}

u32 NARC_GetMemberSize(NARC *narc, u32 memberIndex) {
    u32 fileStart;
    u32 fileEnd;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_ReadFile(&narc->file, &fileEnd, 4);

    return fileEnd - fileStart;
}

void NARC_ReadFromMember(NARC *narc, u32 memberIndex, u32 offset, u32 bytesToRead, void *dest) {
    u32 fileStart;

    GF_ASSERT(narc->numFiles > memberIndex);

    FS_SeekFile(&narc->file, narc->fatbStart + 12 + memberIndex * 8, FS_SEEK_SET);
    FS_ReadFile(&narc->file, &fileStart, 4);
    FS_SeekFile(&narc->file, narc->fimgStart + 8 + fileStart + offset, FS_SEEK_SET);
    FS_ReadFile(&narc->file, dest, bytesToRead);
}

void NARC_ReadFile(NARC *narc, u32 bytesToRead, void *dest) {
    FS_ReadFile(&narc->file, dest, bytesToRead);
}

void NARC_Seek(NARC *narc, u32 offset) {
    FS_SeekFile(&narc->file, offset, FS_SEEK_CUR);
}

u16 NARC_GetFileCount(NARC *narc) {
    return narc->numFiles;
}
