#include "r_frame.h"
#include "color.h"
#include "isize.h"
#include "r_def.h"
#include <stdlib.h>

struct R_Frame R_init_frame(void)
{
    struct R_Frame ret;
    ret.pixels = malloc(R_n_pixels() * sizeof(*ret.pixels));

    return ret;
}

void R_deinit_frame(struct R_Frame *self)
{
    free(self->pixels);
}

void R_clear_frame(struct R_Frame *self)
{
    for (isize_t i = 0; i < R_n_pixels(); ++i) {
        self->pixels[i] = R_rgb_color(0, 0, 0);
    }
}

void R_update_frame_res(struct R_Frame *self)
{
    self->pixels = realloc(self->pixels, R_n_pixels() * sizeof(*self->pixels));
}
