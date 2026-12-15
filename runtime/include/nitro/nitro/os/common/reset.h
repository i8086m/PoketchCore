#ifndef NITRO_OS_RESET_H_
#define NITRO_OS_RESET_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

void OS_InitReset();

#ifdef SDK_ARM9
    void OS_ResetSystem(u32 parameter);
#else
    void OS_ResetSystem();
#endif

BOOL OS_IsResetOccurred();

inline u32 OS_GetResetParameter ()
{
	return (u32) * (u32 *)HW_RESET_PARAMETER_BUF;
}

#ifdef __cplusplus
}
#endif

#endif
