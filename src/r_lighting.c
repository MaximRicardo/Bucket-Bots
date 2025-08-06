#include "r_lighting.h"
#include "r_palette.h"

float R_dist_fade_brightness(float depth)
{
    return 1.f - (depth / 25.f);
}

isize_t R_dist_fade(isize_t color, float depth)
{
    return R_set_color_brightness(color, R_dist_fade_brightness(depth));
}
