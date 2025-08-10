#pragma once

#include "isize.h"
#include "m_sector.h"
#include "r_frame.h"

float R_dist_fade_brightness(float depth);
isize_t R_apply_lighting(isize_t color, float depth,
                         const struct M_Sector *sector);

void R_darken_frame(float divisor, struct R_Frame *frame);
