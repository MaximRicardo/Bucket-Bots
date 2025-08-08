#include "tx_tex.h"
#include "color.h"
#include "err_funcs.h"
#include "f_funcs.h"
#include "idx_index.h"
#include "isize.h"
#include "r_def.h"
#include "r_frame.h"
#include "r_palette.h"
#include "vec2i.h"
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
    // textures beginning with '+' are marked as sky textures
    ret.is_sky = F_file_name_starts_with(path, '+');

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

void Tx_render(const struct Tx_Tex *self, struct R_Frame *frame,
               struct Vec2i pos, struct Vec2 scale)
{
    if (pos.x >= R_scr_width || pos.y >= R_scr_height)
        return;

    int32_t scr_end_x = pos.x + self->width * scale.x;
    int32_t scr_end_y = pos.y + self->height * scale.y;

    for (int32_t y = pos.y; y < scr_end_y; ++y) {
        for (int32_t x = pos.x; x < scr_end_x; ++x) {
            int32_t tex_x = (x - pos.x) / scale.x;
            int32_t tex_y = (y - pos.y) / scale.y;
            isize_t txl = Idx_2d_to_1d(Vec2i(tex_x, tex_y), self->width);
            if (self->texels[txl] == R_TRANSPARENT_IDX)
                continue;

            isize_t pxl = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
            frame->pixels[pxl] = R_cur_palette[self->texels[txl]];
        }
    }
}

void Tx_mirror_hor(struct Tx_Tex *self)
{
    for (int32_t y = 0; y < self->height; ++y) {
        for (int32_t x = 0; x < self->width / 2; ++x) {
            isize_t a = Idx_2d_to_1d(Vec2i(x, y), self->width);
            isize_t b =
                Idx_2d_to_1d(Vec2i(self->width - x - 1, y), self->width);

            uint8_t tmp = self->texels[a];
            self->texels[a] = self->texels[b];
            self->texels[b] = tmp;
        }
    }
}

void Tx_mirror_ver(struct Tx_Tex *self)
{
    for (int32_t y = 0; y < self->height / 2; ++y) {
        for (int32_t x = 0; x < self->width; ++x) {
            isize_t a = Idx_2d_to_1d(Vec2i(x, y), self->width);
            isize_t b =
                Idx_2d_to_1d(Vec2i(x, self->height - y - 1), self->width);

            uint8_t tmp = self->texels[a];
            self->texels[a] = self->texels[b];
            self->texels[b] = tmp;
        }
    }
}

DEFINE_VECTORIMPL_FUNCS(Tx_TexVec, struct Tx_Tex)
