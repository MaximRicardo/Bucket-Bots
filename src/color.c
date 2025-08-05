#include "color.h"
#include <stdint.h>

struct ColorRGBA ColorRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    struct ColorRGBA ret;
    ret.r = r;
    ret.g = g;
    ret.b = b;
    ret.a = a;
    return ret;
}

struct ColorRGBA ColorRGBA_no_a(uint8_t r, uint8_t g, uint8_t b)
{
    return ColorRGBA(r, g, b, 255);
}

bool Color_is_transparent(const struct ColorRGBA color)
{
    return color.r == COLOR_TRANSPARENT.r && color.g == COLOR_TRANSPARENT.g &&
           color.b == COLOR_TRANSPARENT.b;
}
