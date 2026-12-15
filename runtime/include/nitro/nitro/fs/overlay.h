#pragma once

#include <nitro/types.h>


typedef u32 FSOverlayID;

#define FS_EXTERN_OVERLAY(name)
#define FS_OVERLAY_ID(name) 0

typedef void (*FSOverlayInitFunc)();


typedef struct {
    u32 id;
    u8 *ram_address;
    u32 ram_size;
    u32 bss_size;
    FSOverlayInitFunc *sinit_init;
    FSOverlayInitFunc *sinit_init_end;
    u32 file_id;
    u32 compressed: 24;
    u32 flag: 8;
} FSOverlayInfoHeader;


typedef enum {
    MI_PROCESSOR_ARM9 = 0,
    MI_PROCESSOR_ARM7 = 1
} MIProcessor;

typedef struct {
    u32 offset;
    u32 length;
} CARDRomRegion;


typedef struct {
    FSOverlayInfoHeader header;
    MIProcessor target;
    CARDRomRegion file_pos;
} FSOverlayInfo;
