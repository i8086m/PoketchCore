
#pragma once

#define ROCKET_DISPLAY_WIDTH  256
#define ROCKET_DISPLAY_HEIGHT 192
#define ROCKET_FPS 60


extern uint32_t rocketFramebuffer[ROCKET_DISPLAY_WIDTH * ROCKET_DISPLAY_HEIGHT];

void Rocket_Init();
void Rocket_RenderFrame();
