#pragma once

#include "gx.h"

void GXS_LoadBGPltt(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadOBJPltt(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadOBJ(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG0Scr(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG1Scr(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG2Scr(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG3Scr(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG0Char(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG1Char(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG2Char(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadBG3Char(const void *pSrc, uint32_t offset, uint32_t szByte);

void GXS_LoadOAM(const void * pSrc, uint32_t offset, uint32_t szByte);
