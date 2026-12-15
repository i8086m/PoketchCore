#include <nitro/nitro/mi/uncompress.h>

void MI_UncompressLZ8(const void *srcp, void *destp) {
}


u32 MI_GetUncompressedSize(const void *srcp) {
    return (*(u32 *) srcp >> 8);
}
