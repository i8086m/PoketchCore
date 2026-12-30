#pragma once

#include <nitro/types.h>

#define FS_FILE_NAME_MAX    127

#define FS_DMA_NOT_USE      ((uint32_t) ~0)

typedef enum {
    FS_SEEK_SET,
    FS_SEEK_CUR,
    FS_SEEK_END
} FSSeekFileMode;

#define FS_FILE_STATUS_BUSY                 0x00000001
#define FS_FILE_STATUS_CANCEL               0x00000002
#define FS_FILE_STATUS_SYNC                 0x00000004
#define FS_FILE_STATUS_ASYNC                0x00000008
#define FS_FILE_STATUS_IS_FILE              0x00000010
#define FS_FILE_STATUS_IS_DIR               0x00000020
#define FS_FILE_STATUS_OPERATING            0x00000040

#define FS_FILE_STATUS_USER_RESERVED_BIT    0x00010000
#define FS_FILE_STATUS_USER_RESERVED_MASK   0xFFFF0000

struct FSFile;

typedef struct {
    struct FSArchive *arc;
    uint16_t own_id;
    uint16_t index;
    uint32_t pos;
} FSDirPos;

typedef struct {
    struct FSArchive *arc;
    uint32_t file_id;
} FSFileID;

typedef struct {
    union {
        FSFileID file_id;
        FSDirPos dir_id;
    };

    uint32_t is_directory;
    uint32_t name_len;
    char name[FS_FILE_NAME_MAX + 1];
} FSDirEntry;

typedef struct {
    FSDirPos pos;
} FSSeekDirInfo;

typedef struct {
    FSDirEntry *p_entry;
    bool skip_string;
} FSReadDirInfo;

typedef struct {
    FSDirPos pos;
    const char *path;
    bool find_directory;

    union {
        FSFileID *file;
        FSDirPos *dir;
    } result;
} FSFindPathInfo;

typedef struct {
    uint8_t *buf;
    uint32_t buf_len;
    uint16_t total_len;
    uint16_t dir_id;
} FSGetPathInfo;

typedef struct {
    FSFileID id;
} FSOpenFileFastInfo;

typedef struct {
    uint32_t top;
    uint32_t bottom;
    uint32_t index;
} FSOpenFileDirectInfo;

typedef struct {
    uint32_t reserved;
} FSCloseFileInfo;

typedef struct {
    void *dst;
    uint32_t len_org;
    uint32_t len;
} FSReadFileInfo;

typedef struct {
    const void *src;
    uint32_t len_org;
    uint32_t len;
} FSWriteFileInfo;

typedef struct FSFile {
    uint32_t stat;

    union {
        struct {
            uint32_t own_id;
            uint32_t top;
            uint32_t bottom;
            uint32_t pos;
        } file;

        struct {
            FSDirPos pos;
            uint32_t parent;
        } dir;
    } prop;

    union {
        FSReadFileInfo readfile;
        FSWriteFileInfo writefile;
        FSSeekDirInfo seekdir;
        FSReadDirInfo readdir;
        FSFindPathInfo findpath;
        FSGetPathInfo getpath;
        FSOpenFileFastInfo openfilefast;
        FSOpenFileDirectInfo openfiledirect;
        FSCloseFileInfo closefile;
    } arg;
} FSFile;


void FS_Init(uint32_t default_dma_no);

void FS_InitFile(FSFile *p_file);

bool FS_OpenFile(FSFile *p_file, const char *path);

bool FS_SeekFile(FSFile *p_file, int32_t offset, FSSeekFileMode origin);

int32_t FS_ReadFile(FSFile *p_file, void *dst, int32_t len);

bool FS_CloseFile(FSFile *p_file);

int32_t FS_WriteFile(FSFile *p_file, const void *src, int32_t len);
