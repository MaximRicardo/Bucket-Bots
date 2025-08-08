#include "r_frame.h"
#include "color.h"
#include "isize.h"
#include "r_def.h"
#include <float.h>
#include <stdlib.h>

static bool clear_pixels = false;

struct R_Frame R_Frame(void)
{
    struct R_Frame ret;
    ret.pixels = malloc(R_n_pixels() * sizeof(*ret.pixels));
    ret.px_depths = malloc(R_n_pixels() * sizeof(*ret.px_depths));
    ret.clmn_depths = malloc(R_scr_width * sizeof(*ret.clmn_depths));
    return ret;
}

void R_Frame_deinit(struct R_Frame *self)
{
    free(self->pixels);
    free(self->px_depths);
    free(self->clmn_depths);
}

void R_clear_frame(struct R_Frame *self)
{
    for (isize_t i = 0; i < R_n_pixels(); ++i) {
        if (clear_pixels)
            self->pixels[i] = ColorRGBA_no_a(0, 0, 0);
        self->px_depths[i] = FLT_MAX;
    }

    for (isize_t i = 0; i < R_scr_width; ++i) {
        self->clmn_depths[i] = FLT_MAX;
    }
}

void R_update_frame_res(struct R_Frame *self)
{
    self->pixels = realloc(self->pixels, R_n_pixels() * sizeof(*self->pixels));
    self->px_depths =
        realloc(self->px_depths, R_n_pixels() * sizeof(*self->px_depths));
    self->clmn_depths =
        realloc(self->clmn_depths, R_scr_width * sizeof(*self->clmn_depths));
}
