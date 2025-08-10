#pragma once

#include "color.h"
#include "isize.h"

#define R_N_PALETTES 14
#define R_PALETTE_WIDTH 16
#define R_PALETTE_HEIGHT 16
// WARN: DO NOT SET ABOVE 256 !
#define R_PALETTE_SIZE (R_PALETTE_WIDTH * R_PALETTE_HEIGHT)
#define R_TRANSPARENT_IDX 247

#define R_DEFAULT_PALETTE 0
#define R_FIRST_DMG_PALETTE 2
#define R_LAST_DMG_PALETTE 8
#define R_FIRST_PICKUP_PALETTE 10
#define R_LAST_PICKUP_PALETTE 12

#define R_N_COLORMAPS 34
#define R_COLORMAP_SIZE 256
#define R_N_LIGHTING_COLORMAPS 32

extern const struct ColorRGBA R_palettes[R_N_PALETTES][R_PALETTE_SIZE];
extern const struct ColorRGBA *R_cur_palette;

extern isize_t R_colormaps[R_N_COLORMAPS][R_COLORMAP_SIZE];

isize_t R_closest_pal_color(isize_t palette, struct ColorRGBA color);
// brightness gets clamped to between 0 and 1
isize_t R_set_color_brightness(isize_t color, float new_brightness);

void R_change_palette(isize_t new_palette, float time_til_default);
isize_t R_cur_palette_idx(void);
void R_update_palette(float delta_time);
