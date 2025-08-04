#include "math_fov.h"
#include "r_def.h"
#include <math.h>

float Math_hfov_to_v(float hfov)
{
    // if you want an explanation for how tf this works, i can't give u one cuz
    // i just stole this from one of my old projects and i've long since
    // forgotten how i cooked this up.
    float aspect_ratio = (float)R_scr_width / R_scr_height;
    return 2.f * atanf(tanf(hfov / 2.f) / aspect_ratio);
}
