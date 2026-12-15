#include <nitro/fs/file.h>

#include <stdio.h>
#include <string.h>

#define BASE_ASSET_PATH "C:\\Users\\Admin\\WORKSPACE\\PoketchCore\\runtime_assets\\"


u32 FS_GetLength(const FSFile *p_file) {
    return p_file->prop.file.bottom - p_file->prop.file.top;
}


// Helper to extract/store FILE* safely inside the existing FSFile struct memory
static FILE *GetNativeFile(FSFile *p_file) {
    FILE *fp = NULL;
    if (p_file != NULL) {
        memcpy(&fp, p_file, sizeof(FILE *));
    }
    return fp;
}

static void SetNativeFile(FSFile *p_file, FILE *fp) {
    if (p_file != NULL) {
        memcpy(p_file, &fp, sizeof(FILE *));
    }
}


void FS_InitFile(FSFile *p_file) {
    if (p_file != NULL) {
        memset(p_file, 0, sizeof(FSFile));
    }
}

BOOL FS_OpenFile(FSFile *p_file, const char *path) {
    if (p_file == NULL || path == NULL) {
        return FALSE;
    }

    char fullPath[512];
    // Skip leading slash if Nitro path starts with "/" (e.g., "/graphic/poketch.narc")
    const char *relPath = (path[0] == '/' || path[0] == '\\') ? path + 1 : path;

    snprintf(fullPath, sizeof(fullPath), "%s%s", BASE_ASSET_PATH, relPath);

    // Convert forward slashes to Windows backslashes
    for (char *p = fullPath; *p != '\0'; ++p) {
        if (*p == '/') {
            *p = '\\';
        }
    }

    FILE *fp = fopen(fullPath, "rb");
    if (fp == NULL) {
        printf("[FS_OpenFile] Failed to open: %s\n", fullPath);
        return FALSE;
    }

    SetNativeFile(p_file, fp);
    return TRUE;
}

BOOL FS_SeekFile(FSFile *p_file, s32 offset, FSSeekFileMode origin) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == NULL) {
        return FALSE;
    }

    int whence = SEEK_SET;
    switch (origin) {
        case FS_SEEK_SET: whence = SEEK_SET;
            break;
        case FS_SEEK_CUR: whence = SEEK_CUR;
            break;
        case FS_SEEK_END: whence = SEEK_END;
            break;
        default: return FALSE;
    }

    return (fseek(fp, offset, whence) == 0) ? TRUE : FALSE;
}

s32 FS_ReadFile(FSFile *p_file, void *dst, s32 len) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == NULL || dst == NULL || len < 0) {
        return -1;
    }

    size_t bytesRead = fread(dst, 1, (size_t) len, fp);
    return (s32) bytesRead;
}

BOOL FS_CloseFile(FSFile *p_file) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == NULL) {
        return FALSE;
    }

    int res = fclose(fp);
    SetNativeFile(p_file, NULL);
    return (res == 0) ? TRUE : FALSE;
}

u32 FS_SetDefaultDMA(u32 dma_no) {
    return dma_no;
}
