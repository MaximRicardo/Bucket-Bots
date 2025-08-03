#pragma once

#include "isize.h"
#include <stdint.h>

extern int32_t R_scr_width;
extern int32_t R_scr_height;
isize_t R_n_pixels(void);

extern int32_t R_scr_up_width;
extern int32_t R_scr_up_height;
isize_t R_up_n_pixels(void);

extern float R_y_near;
