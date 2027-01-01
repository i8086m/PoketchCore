#pragma once
#include <stdio.h>

typedef enum {
    FS_SEEK_SET,
    FS_SEEK_CUR,
    FS_SEEK_END
} FSSeekFileMode;


typedef struct FSFile {
    FILE *file;
} FSFile;

bool FS_OpenFile(FSFile *p_file, const char *path);

bool FS_SeekFile(FSFile *p_file, int32_t offset, FSSeekFileMode origin);

int32_t FS_ReadFile(FSFile *p_file, void *dst, int32_t len);

bool FS_CloseFile(FSFile *p_file);
