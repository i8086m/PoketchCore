#pragma once


void MI_CpuCopy8(const void *src, void *dest, u32 size);

void MI_CpuCopy16(const void *src, void *dest, u32 size);

void MI_CpuCopy32(const void *src, void *dest, u32 size);

void MI_CpuCopyFast(const void *src, void *dest, u32 size);

void MI_CpuClear8(void *dest, u32 size);

void MI_CpuClear16(void *dest, u32 size);

void MI_CpuClear32(void *dest, u32 size);

void MI_CpuFill8(void *dest, u8 data, u32 size);

void MI_CpuFill16(void *dest, u16 data, u32 size);

void MI_CpuFill32(void *dest, u32 data, u32 size);

void MI_CpuFillFast(void *dest, u32 data, u32 size);
