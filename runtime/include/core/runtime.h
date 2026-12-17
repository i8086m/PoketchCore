
#pragma once

#define FB_WIDTH  256
#define FB_HEIGHT 192
#define FPS       60

void RuntimeInit();

void RuntimeUpdate();

uint32_t *getFramebuffer();