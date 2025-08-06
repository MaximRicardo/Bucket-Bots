#include "tx_tex.h"
#include "color.h"
#include "err_funcs.h"
#include "isize.h"
#include "r_palette.h"
#include "vector.h"
#include <stdint.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"

struct Tx_Tex Tx_Tex(const char *path)
{
    int width, height, n_channels;
    uint8_t *data = stbi_load(path, &width, &height, &n_channels, 3);

    if (stbi_failure_reason())
        Err_crash("couldn't load the texture '%s': %s\n", path,
                  stbi_failure_reason());
    if (n_channels < 3)
        Err_crash("%d channel textures aren't supported.\n", n_channels);

    isize_t n_texels = (isize_t)width * height;

    struct Tx_Tex ret;
    ret.texels = malloc(n_texels * sizeof(*ret.texels));
    ret.width = width;
    ret.height = height;

    for (isize_t i = 0; i < n_texels; ++i) {
        isize_t off = i * n_channels;
        struct ColorRGBA c =
            ColorRGBA_no_a(data[off], data[off + 1], data[off + 2]);
        ret.texels[i] = R_closest_pal_color(R_DEFAULT_PALETTE, c);
    }
    free(data);

    return ret;
}

void Tx_Tex_deinit(struct Tx_Tex *self)
{
    free(self->texels);
}

struct Vec2i Tx_norm_to_phys(const struct Tx_Tex *self,
                             struct Vec2 norm_texel_pos)
{
    return Vec2i(norm_texel_pos.x * (self->width - 1),
                 norm_texel_pos.y * (self->height - 1));
}

isize_t Tx_n_texels(const struct Tx_Tex *self)
{
    return (isize_t)self->width * self->height;
}

DEFINE_VECTORIMPL_FUNCS(Tx_TexVec, struct Tx_Tex)
