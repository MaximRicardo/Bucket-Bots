#pragma once

#include "macros.h"
#include <stdbool.h>
#include <stdint.h>

struct ColorRGBA {

    uint8_t r, g, b, a;
} ATTRIBUTE((packed));

#define COLOR_TRANSPARENT ColorRGBA_no_a(0, 255, 255)

struct ColorRGBA ColorRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
// alpha channel defaults to 255
struct ColorRGBA ColorRGBA_no_a(uint8_t r, uint8_t g, uint8_t b);

bool Color_is_transparent(const struct ColorRGBA color);
