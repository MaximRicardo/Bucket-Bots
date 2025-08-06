#include "r_palette.h"
#include "isize.h"
#include "math_funcs.h"
#include <assert.h>
#include <stdint.h>

const struct ColorRGBA R_palettes[R_N_PALETTES][R_PALETTE_SIZE] =
#include "palette.data"
    ;

const struct ColorRGBA *R_cur_palette = R_palettes[R_DEFAULT_PALETTE];

isize_t R_colormaps[R_N_COLORMAPS][R_COLORMAP_SIZE] =
#include "colormap.data"
    ;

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
