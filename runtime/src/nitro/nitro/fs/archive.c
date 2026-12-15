#include <nitro/nitro/fs/archive.h>

void FS_InitArchive(FSArchive *p_arc) {
}

FSArchive *FS_FindArchive(const char *name, int name_len) {
    return 0;
}

BOOL FS_RegisterArchiveName(FSArchive *p_arc, const char *name, u32 name_len) {
    return 0;
}

void FS_ReleaseArchiveName(FSArchive *p_arc) {
}

BOOL FS_LoadArchive(FSArchive *p_arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size, FS_ARCHIVE_READ_FUNC read_func,
                    FS_ARCHIVE_WRITE_FUNC write_func) {
    return 0;
}

BOOL FS_UnloadArchive(FSArchive *p_arc) {
    return 0;
}

u32 FS_LoadArchiveTables(FSArchive *p_arc, void *p_mem, u32 max_size) {
    return 0;
}

void *FS_UnloadArchiveTables(FSArchive *p_arc) {
    return 0;
}

BOOL FS_SuspendArchive(FSArchive *p_arc) {
    return 0;
}

BOOL FS_ResumeArchive(FSArchive *p_arc) {
    return 0;
}

void FS_SetArchiveProc(struct FSArchive *p_arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags) {
}

void FS_NotifyArchiveAsyncEnd(FSArchive *p_arc, FSResult ret) {
}

void FSi_EndArchive() {
}


const char *FS_GetArchiveName(const FSArchive *p_arc) {
    return p_arc->name.ptr;
}

u32 FS_GetArchiveBase(const FSArchive *p_arc) {
    return p_arc->base;
}

u32 FS_GetArchiveFAT(const FSArchive *p_arc) {
    return p_arc->fat;
}

u32 FS_GetArchiveFNT(const FSArchive *p_arc) {
    return p_arc->fnt;
}

u32 FS_GetArchiveOffset(const FSArchive *p_arc, u32 pos) {
    return p_arc->base + pos;
}

BOOL FS_IsArchiveLoaded(volatile const FSArchive *p_arc) {
    return (p_arc->flag & FS_ARCHIVE_FLAG_LOADED) ? TRUE : FALSE;
}

BOOL FS_IsArchiveTableLoaded(volatile const FSArchive *p_arc) {
    return (p_arc->flag & FS_ARCHIVE_FLAG_TABLE_LOAD) ? TRUE : FALSE;
}

BOOL FS_IsArchiveSuspended(volatile const FSArchive *p_arc) {
    return (p_arc->flag & FS_ARCHIVE_FLAG_SUSPEND) ? TRUE : FALSE;
}
