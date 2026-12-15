#ifndef NITRO_OS_TCM_H_
#define NITRO_OS_TCM_H_

#ifdef __cplusplus
extern "C" {
#endif

void OS_EnableITCM();
void OS_DisableITCM();

void OS_SetITCMParam(u32 param);
u32 OS_GetITCMParam();

static inline u32 OS_GetITCMAddress ()
{
	return (u32)HW_ITCM;
}

void OS_EnableDTCM();
void OS_DisableDTCM();

void OS_SetDTCMParam(u32 param);
u32 OS_GetDTCMParam();

void OS_SetDTCMAddress(u32 address);
u32 OS_GetDTCMAddress();

#ifdef __cplusplus
}
#endif

#endif
