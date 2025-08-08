#pragma once

#include "m_sector.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include <stdint.h>

#define R_SKY_HEIGHT_BOOST 1000.f

struct R_VisplSpan {

    int32_t start_x;
    int32_t end_x;

    // used for texture mapping
    struct Vec2 start_wrld;
    struct Vec2 end_wrld;

    float depth;
};

struct R_VisplSpan R_VisplSpan(int32_t start_x, int32_t end_x,
                               struct Vec2 start_wrld, struct Vec2 end_wrld,
                               float depth);

struct R_Visplane {

    int32_t start_y;
    int32_t height;
    struct R_VisplSpan *spans;
};

struct R_Visplane R_Visplane(int32_t start_y, int32_t end_y);
void R_Visplane_deinit(struct R_Visplane *self);

void R_render_visplane(const struct R_Visplane *self, const struct Tx_Tex *tex,
                       struct R_Frame *frame, const struct M_Sector *parent);
