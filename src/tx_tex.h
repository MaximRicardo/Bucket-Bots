#pragma once

#include "vector.h"
#include <stdint.h>

struct Tx_Tex {

    struct ColorRGBA *texels;
    int32_t width;
    int32_t height;
};

struct Tx_Tex Tx_Tex(const char *path);
void Tx_Tex_deinit(struct Tx_Tex *self);

VECTORIMPL_CREATE_STRUCT(Tx_TexVec, struct Tx_Tex);
DECLARE_VECTORIMPL_FUNCS(Tx_TexVec, struct Tx_Tex)
