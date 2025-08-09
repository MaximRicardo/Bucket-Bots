#include "r_palette.h"
#include "isize.h"
#include "macros.h"
#include "math_funcs.h"
#include <assert.h>
#include <float.h>
#include <stdint.h>

const struct ColorRGBA R_palettes[R_N_PALETTES][R_PALETTE_SIZE] =
#include "palette.data"
    ;

const struct ColorRGBA *R_cur_palette = R_palettes[R_DEFAULT_PALETTE];

isize_t R_colormaps[R_N_COLORMAPS][R_COLORMAP_SIZE] =
#include "colormap.data"
    ;

static float to_default_cd = FLT_MAX;

// from https://quakewiki.org/wiki/Quake_palette written by metlslime
isize_t R_closest_pal_color(isize_t palette, struct ColorRGBA color)
{
    isize_t best_index = -1;
    int32_t best_dist = 0;

    uint8_t rgb[3] = {color.r, color.g, color.b};

    for (isize_t i = 0; i < 256; i++) {
        int32_t dist = 0;

        uint8_t other[3] = {R_palettes[palette][i].r, R_palettes[palette][i].g,
                            R_palettes[palette][i].b};

        for (isize_t j = 0; j < 3; j++) {
            int32_t d = MATH_ABS(rgb[j] - other[j]);
            dist += d * d;
        }

        if (best_index == -1 || dist < best_dist) {
            best_index = i;
            best_dist = dist;
        }
    }

    return best_index;
}

isize_t R_set_color_brightness(isize_t color, float new_brightness)
{
    isize_t max_lighting_map = R_N_LIGHTING_COLORMAPS - 1;

    isize_t colormap = new_brightness * max_lighting_map;
    colormap = MATH_CLAMP(colormap, 0, max_lighting_map);
    // colormaps go from bright to dark
    colormap = max_lighting_map - colormap;

    return R_colormaps[colormap][color];
}

void R_change_palette(isize_t new_palette, float time_til_default)
{
    R_cur_palette = R_palettes[new_palette];
    to_default_cd = time_til_default;
}

isize_t R_cur_palette_idx(void)
{
    return (R_cur_palette - R_palettes[0]) / S_ARR_LEN(R_palettes[0]);
}

void R_update_palette(float delta_time)
{
    to_default_cd -= delta_time;
    if (to_default_cd <= 0.f) {
        to_default_cd = FLT_MAX;
        R_cur_palette = R_palettes[R_DEFAULT_PALETTE];
    }
}
