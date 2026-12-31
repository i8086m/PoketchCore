#include <nitro/file.h>

#include <stdio.h>
#include <string.h>


// Helper to extract/store FILE* safely inside the existing FSFile struct memory
static FILE *GetNativeFile(FSFile *p_file) {
    FILE *fp = nullptr;
    if (p_file != nullptr) {
        memcpy(&fp, p_file, sizeof(FILE *));
    }
    return fp;
}

static void SetNativeFile(FSFile *p_file, FILE *fp) {
    if (p_file != nullptr) {
        memcpy(p_file, &fp, sizeof(FILE *));
    }
}


void FS_InitFile(FSFile *p_file) {
    if (p_file != nullptr) {
        memset(p_file, 0, sizeof(FSFile));
    }
}

bool FS_OpenFile(FSFile *p_file, const char *path) {
    if (p_file == nullptr || path == nullptr) {
        return false;
    }

    FILE *fp = fopen(path, "rb");
    if (fp == nullptr) {
        printf("[FS_OpenFile] Failed to open: %s\n", path);
        return false;
    }

    SetNativeFile(p_file, fp);
    return true;
}


bool FS_SeekFile(FSFile *p_file, int32_t offset, FSSeekFileMode origin) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == nullptr) {
        return false;
    }

    int whence = SEEK_SET;
    switch (origin) {
        case FS_SEEK_SET: whence = SEEK_SET;
            break;
        case FS_SEEK_CUR: whence = SEEK_CUR;
            break;
        case FS_SEEK_END: whence = SEEK_END;
            break;
        default: return false;
    }

    return (fseek(fp, offset, whence) == 0) ? true : false;
}

int32_t FS_ReadFile(FSFile *p_file, void *dst, int32_t len) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == nullptr || dst == nullptr || len < 0) {
        return -1;
    }

    size_t bytesRead = fread(dst, 1, (size_t) len, fp);
    return (int32_t) bytesRead;
}

bool FS_CloseFile(FSFile *p_file) {
    FILE *fp = GetNativeFile(p_file);
    if (fp == nullptr) {
        return false;
    }

    int res = fclose(fp);
    SetNativeFile(p_file, nullptr);
    return (res == 0) ? true : false;
}
