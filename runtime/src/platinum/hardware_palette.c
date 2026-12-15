#include "hardware_palette.h"

#include <nitro.h>
#include <string.h>

u16 *GetHardwareMainBgPaletteAddress() {
    return (u16 *) HW_BG_PLTT;
}

u32 GetHardwareMainBgPaletteSize() {
    return HW_BG_PLTT_SIZE;
}

u16 *GetHardwareSubBgPaletteAddress() {
    return (u16 *) HW_DB_BG_PLTT;
}

u32 GetHardwareSubBgPaletteSize() {
    return HW_DB_BG_PLTT_SIZE;
}

u16 *GetHardwareMainObjPaletteAddress() {
    return (u16 *) HW_OBJ_PLTT;
}

u16 *GetHardwareSubObjPaletteAddress() {
    return (u16 *) HW_DB_OBJ_PLTT;
}
