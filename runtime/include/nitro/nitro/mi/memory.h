#pragma once


#include <nitro/types.h>


void MIi_CpuClear16(u16 data, void *destp, u32 size);

void MIi_CpuCopy16(const void *srcp, void *destp, u32 size);

void MIi_CpuSend16(const void *srcp, volatile void *destp, u32 size);

void MIi_CpuClear32(u32 data, void *destp, u32 size);

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void MIi_CpuSend32(const void *srcp, volatile void *destp, u32 size);

void MIi_CpuClearFast(u32 data, void *destp, u32 size);

void MIi_CpuCopyFast(const void *srcp, void *destp, u32 size);


void MI_CpuCopy32(const void *src, void *dest, u32 size);

void MI_CpuFill16(void *dest, u16 data, u32 size);

void MI_CpuClear16(void *dest, u32 size);

void MI_CpuCopy16(const void *src, void *dest, u32 size);

void MI_CpuFillFast(void *dest, u32 data, u32 size);

void MI_CpuCopy8(const void *src, void *dest, u32 size);

void MI_CpuFill8(void *dest, u8 data, u32 size);


void MI_CpuClear8(void *dest, u32 size);


void MI_CpuCopyFast(const void *src, void *dest, u32 size);

void MI_CpuClearFast(void *dest, u32 size);

void MI_CpuFill32(void *dest, u32 data, u32 size);

void MI_CpuClear32(void *dest, u32 size);
