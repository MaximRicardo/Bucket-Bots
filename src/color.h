#pragma once

#include <stdint.h>

struct ColorRGBA {

    uint8_t r, g, b, a;
};

#define COLOR_RED (struct ColorRGBA){.r = 255, .g = 0, .b = 0, .a = 255}
#define COLOR_GREEN (struct ColorRGBA){.r = 0, .g = 255, .b = 0, .a = 255}
#define COLOR_BLUE (struct ColorRGBA){.r = 0, .g = 0, .b = 255, .a = 255}
#define COLOR_WHITE (struct ColorRGBA){.r = 255, .g = 255, .b = 255, .a = 255}

// alpha channel defaults to 255
struct ColorRGBA R_rgb_color(uint8_t r, uint8_t g, uint8_t b);
