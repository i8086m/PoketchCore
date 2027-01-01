#pragma once

#define ROCKET_DISPLAY_WIDTH  256
#define ROCKET_DISPLAY_HEIGHT 192
#define ROCKET_FPS 60

const uint32_t *Rocket_GetFramebuffer();

void Rocket_Init();

void Rocket_RenderFrame();
