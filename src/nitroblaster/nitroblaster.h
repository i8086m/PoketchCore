#pragma once

#include <stdint.h>

void Nitroblaster_Init();

void Nitroblaster_Shutdown();

void Nitroblaster_Render(int16_t *stereo, unsigned frames);

void Nitroblaster_PlaySequence(uint32_t seqID);
