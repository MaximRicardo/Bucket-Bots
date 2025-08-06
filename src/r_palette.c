#include "r_palette.h"
#include "isize.h"
#include "math_funcs.h"
#include <stdint.h>

const struct ColorRGBA R_palettes[R_N_PALETTES][R_PALETTE_SIZE] =
#include "palette.data"
    ;

const struct ColorRGBA *R_cur_palette = R_palettes[R_DEFAULT_PALETTE];

// from https://quakewiki.org/wiki/Quake_palette written by metlslime
isize_t R_closest_pal_color(isize_t palette, struct ColorRGBA color)
{
    isize_t i, j;
    isize_t best_index = -1;
    int32_t best_dist = 0;

    uint8_t rgb[3] = {color.r, color.g, color.b};

    for (i = 0; i < 256; i++) {
        int32_t dist = 0;

        uint8_t other[3] = {R_palettes[palette][i].r, R_palettes[palette][i].g,
                            R_palettes[palette][i].b};

        for (j = 0; j < 3; j++) {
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
