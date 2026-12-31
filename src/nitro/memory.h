#pragma once


void MI_CpuCopy8(const void *src, void *dest, uint32_t size);

void MI_CpuCopy16(const void *src, void *dest, uint32_t size);

void MI_CpuCopy32(const void *src, void *dest, uint32_t size);

void MI_CpuFill16(void *dest, uint16_t data, uint32_t size);

void MI_CpuFill32(void *dest, uint32_t data, uint32_t size);
