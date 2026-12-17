#pragma once

// Equivalent to GX_RGB_ constants
#define COLOR_RGB_R_MASK  0x001F
#define COLOR_RGB_G_SHIFT 5
#define COLOR_RGB_B_SHIFT 10

#define ColorR(source) ((source) & COLOR_RGB_R_MASK)
#define ColorG(source) (((source) >> COLOR_RGB_G_SHIFT) & COLOR_RGB_R_MASK)
#define ColorB(source) (((source) >> COLOR_RGB_B_SHIFT) & COLOR_RGB_R_MASK)
#define RGB(r, g, b)   (((b) << COLOR_RGB_B_SHIFT) | ((g) << COLOR_RGB_G_SHIFT) | (r))
