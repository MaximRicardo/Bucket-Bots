#include "r_def.h"

int32_t R_scr_width = 320;
int32_t R_scr_height = 200;

int32_t R_scr_up_width = 1280;
int32_t R_scr_up_height = 800;

float R_y_near = 0.01f;

isize_t R_n_pixels(void)
{
    return (isize_t)R_scr_width * R_scr_height;
}

isize_t R_up_n_pixels(void)
{
    return (isize_t)R_scr_up_width * R_scr_up_height;
}
