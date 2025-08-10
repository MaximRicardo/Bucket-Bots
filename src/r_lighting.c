#include "r_lighting.h"
#include "idx_index.h"
#include "isize.h"
#include "r_def.h"
#include "r_palette.h"
#include "vec2i.h"
#include <stdint.h>

float R_dist_fade_brightness(float depth)
{
    return 1.f - (depth / 25.f);
}

isize_t R_apply_lighting(isize_t color, float depth,
                         const struct M_Sector *sector)
{
    float brightness = sector->brightness;
    brightness -= 1.f - R_dist_fade_brightness(depth);
    return R_set_color_brightness(color, brightness);
}

void R_darken_frame(float divisor, struct R_Frame *frame)
{
    for (int32_t y = 0; y < R_scr_height; ++y) {
        for (int32_t x = 0; x < R_scr_width; ++x) {
            isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);

            frame->pixels[idx].r /= divisor;
            frame->pixels[idx].g /= divisor;
            frame->pixels[idx].b /= divisor;
        }
    }
}
