#pragma once


void CP_SetDiv32_32(u32 numer, u32 denom);

// {
// reg_CP_DIVCNT = CP_DIV_32_32BIT_MODE;
// CP_SetDivImm32_32_NS_(numer, denom);
// }


#define CP_DIV_32_32BIT_MODE    (0UL << REG_CP_DIVCNT_MODE_SHIFT)
#define CP_DIV_64_32BIT_MODE    (1UL << REG_CP_DIVCNT_MODE_SHIFT)
#define CP_DIV_64_64BIT_MODE    (2UL << REG_CP_DIVCNT_MODE_SHIFT)

void CP_SetDivControl(u16 parameter);

void CP_SetDivImm32_32_NS_(u32 numer, u32 denom);

void CP_SetDivImm64_32_NS_(u64 numer, u32 denom);

void CP_SetDivImm64_64_NS_(u64 numer, u64 denom);

void CP_SetDivImm32_32(u32 numer, u32 denom);

void CP_SetDivImm64_32(u64 numer, u32 denom);

void CP_SetDivImm64_64(u64 numer, u64 denom);

void CP_SetDiv64_32(u64 numer, u32 denom);

void CP_SetDiv64_64(u64 numer, u64 denom);

s32 CP_IsDivBusy();

void CP_WaitDiv();

s64 CP_GetDivResultImm64();

s32 CP_GetDivResultImm32();

s16 CP_GetDivResultImm16();

s8 CP_GetDivResultImm8();

s64 CP_GetDivResult64();

s32 CP_GetDivResult32();

s16 CP_GetDivResult16();

s8 CP_GetDivResult8();

s64 CP_GetDivRemainderImm64();

s32 CP_GetDivRemainderImm32();

s16 CP_GetDivRemainderImm16();

s8 CP_GetDivRemainderImm8();

s64 CP_GetDivRemainder64();

s32 CP_GetDivRemainder32();

s16 CP_GetDivRemainder16();

s8 CP_GetDivRemainder8();
