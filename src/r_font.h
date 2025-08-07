#pragma once

#include "vec2i.h"
#include <stdbool.h>
#include <stdint.h>

#define R_CHAR_WIDTH 7
#define R_CHAR_HEIGHT 13
#define R_CHAR_SIZE Vec2i(R_CHAR_WIDTH, R_CHAR_HEIGHT)

#define R_N_CHARS 95

#define R_BITMAP_ASCII_FIRST 32
#define R_BITMAP_ASCII_LAST 126

extern uint8_t R_font_bitmaps[R_N_CHARS][R_CHAR_HEIGHT];

bool R_active_char_pixel(char c, struct Vec2i pos);
