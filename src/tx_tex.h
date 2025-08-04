#pragma once

#include "isize.h"
#include "vec2.h"
#include "vec2i.h"
#include "vector.h"
#include <stdint.h>

struct Tx_Tex {

    struct ColorRGBA *texels;
    int32_t width;
    int32_t height;
};

struct Tx_Tex Tx_Tex(const char *path);
void Tx_Tex_deinit(struct Tx_Tex *self);
struct Vec2i Tx_norm_to_phys(const struct Tx_Tex *self,
                             struct Vec2 norm_texel_pos);
isize_t Tx_n_texels(const struct Tx_Tex *self);

VECTORIMPL_CREATE_STRUCT(Tx_TexVec, struct Tx_Tex);
DECLARE_VECTORIMPL_FUNCS(Tx_TexVec, struct Tx_Tex)
