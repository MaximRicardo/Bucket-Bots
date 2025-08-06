#pragma once

#include "color.h"
#include "isize.h"

#define R_N_PALETTES 14
#define R_PALETTE_SIZE 256
#define R_DEFAULT_PALETTE 0
#define R_TRANSPARENT_IDX 247

extern const struct ColorRGBA R_palettes[R_N_PALETTES][R_PALETTE_SIZE];
extern const struct ColorRGBA *R_cur_palette;

isize_t R_closest_pal_color(isize_t palette, struct ColorRGBA color);
