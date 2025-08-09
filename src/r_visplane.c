#include "r_visplane.h"
#include "idx_index.h"
#include "isize.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "r_def.h"
#include "r_lighting.h"
#include "r_palette.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

struct R_VisplSpan R_VisplSpan(int32_t start_x, int32_t end_x,
                               struct Vec2 start_wrld, struct Vec2 end_wrld,
                               float depth)
{
    struct R_VisplSpan ret;
    ret.start_x = start_x;
    ret.end_x = end_x;
    ret.start_wrld = start_wrld;
    ret.end_wrld = end_wrld;
    ret.depth = depth;
    return ret;
}

struct R_Visplane R_Visplane(int32_t start_y, int32_t end_y)
{
    struct R_Visplane ret;
    ret.start_y = start_y;
    ret.height = (end_y - start_y) + 1;
    ret.spans = malloc(ret.height * sizeof(*ret.spans));
    return ret;
}

void R_Visplane_deinit(struct R_Visplane *self)
{
    free(self->spans);
}

void R_render_visplane(const struct R_Visplane *self, const struct Tx_Tex *tex,
                       struct R_Frame *frame, const struct M_Sector *parent)
{
    for (int32_t y = self->start_y; y < self->start_y + self->height; ++y) {
        if (y < 0)
            continue;
        else if (y >= R_scr_height)
            break;

        const struct R_VisplSpan *span = &self->spans[y - self->start_y];

        for (int32_t x = span->start_x; x <= span->end_x; ++x) {
            if (x < 0)
                continue;
            else if (x >= R_scr_width)
                break;

            if (frame->clmn_depths[x] != FLT_MAX)
                continue;

            isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
            if (frame->px_depths[idx] != FLT_MAX)
                continue;
            frame->px_depths[idx] = span->depth;

            float t = span->start_x == span->end_x
                          ? 0.f
                          : Math_norm_dist(span->start_x, span->end_x, x);
            struct Vec2 wrld_p = Vec2_mix(span->start_wrld, span->end_wrld, t);
            if (tex->is_sky)
                wrld_p = Vec2_div(wrld_p, R_SKY_HEIGHT_BOOST * 10.f);

            struct Vec2 tex_p =
                Vec2(fabsf(fmodf(wrld_p.x, 1.f)), fabsf(fmodf(wrld_p.y, 1.f)));
            isize_t txl = Idx_2d_to_1d(Tx_norm_to_phys(tex, tex_p), tex->width);
            assert(txl < Tx_n_texels(tex) && txl >= 0);

            // the sky doesn't get depth fog
            isize_t c = tex->is_sky ? tex->texels[txl]
                                    : R_apply_lighting(tex->texels[txl],
                                                       span->depth, parent);
            frame->pixels[idx] = R_cur_palette[c];
        }
    }
}
