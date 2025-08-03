#pragma once

#include "color.h"

struct R_Frame {

    struct ColorRGBA *pixels;
};

struct R_Frame R_init_frame(void);
void R_deinit_frame(struct R_Frame *self);
void R_clear_frame(struct R_Frame *self);
void R_update_frame_res(struct R_Frame *self);
