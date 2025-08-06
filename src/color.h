#pragma once

#include "macros.h"
#include <stdbool.h>
#include <stdint.h>

struct ColorRGBA {

    uint8_t r, g, b, a;
} ATTRIBUTE((packed));

struct ColorRGBA ColorRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
// alpha channel defaults to 255
struct ColorRGBA ColorRGBA_no_a(uint8_t r, uint8_t g, uint8_t b);
