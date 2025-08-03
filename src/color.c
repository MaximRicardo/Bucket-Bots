#include "color.h"

struct ColorRGBA R_rgb_color(uint8_t r, uint8_t g, uint8_t b)
{
    return (struct ColorRGBA){.r = r, .g = g, .b = b, .a = 255};
}
