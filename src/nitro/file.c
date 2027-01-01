#include <nitro/file.h>

#include <stdio.h>
#include <string.h>


bool FS_OpenFile(FSFile *p_file, const char *path) {
    if (p_file == nullptr || path == nullptr) {
        return false;
    }

    p_file->file = fopen(path, "rb");
    if (p_file == nullptr) {
        printf("[FS_OpenFile] Failed to open: %s\n", path);
        return false;
    }

    return true;
}

bool FS_SeekFile(FSFile *p_file, int32_t offset, FSSeekFileMode origin) {
    if (p_file == nullptr) {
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

    return (fseek(p_file->file, offset, whence) == 0) ? true : false;
}

int32_t FS_ReadFile(FSFile *p_file, void *dst, int32_t len) {
    if (p_file == nullptr || dst == nullptr || len < 0) {
        return -1;
    }

    size_t bytesRead = fread(dst, 1, (size_t) len, p_file->file);
    return (int32_t) bytesRead;
}

bool FS_CloseFile(FSFile *p_file) {
    if (p_file == nullptr) {
        return false;
    }

    int res = fclose(p_file->file);
    p_file = nullptr;
    return (res == 0) ? true : false;
}
