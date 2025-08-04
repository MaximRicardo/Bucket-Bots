#pragma once

#include "color.h"

struct R_Frame {

    struct ColorRGBA *pixels;
    float *px_depths;   // one value for each pixel of the screen
    float *clmn_depths; // one value for each column of the screen
};

struct R_Frame R_Frame(void);
void R_Frame_deinit(struct R_Frame *self);
void R_clear_frame(struct R_Frame *self);
void R_update_frame_res(struct R_Frame *self);
