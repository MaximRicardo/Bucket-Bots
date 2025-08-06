#include "r_lighting.h"
#include "r_palette.h"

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
