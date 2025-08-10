#include "tx_load.h"
#include "idx_index.h"
#include "isize.h"
#include "tx_tex.h"
#include "vec2i.h"
#include <stdint.h>
#include <stdlib.h>

#ifndef USE_RAYLIB
#include "err_funcs.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"
#else
#include <raylib.h>
#endif

uint8_t *Tx_stbi_load(const char *path, int *x, int *y, int *comp, int req_comp)
{
#ifndef USE_RAYLIB
    uint8_t *data = stbi_load(path, x, y, comp, req_comp);
    if (stbi_failure_reason())
        Err_crash("couldn't load the texture '%s': %s\n", path,
                  stbi_failure_reason());

    return data;
#else
    // should be taken into account but i have to finish this game in an hour
    (void)req_comp;

    struct Image img = LoadImage(path);
    *x = img.width;
    *y = img.height;
    *comp = 3;

    uint8_t *data = malloc((img.width * img.height * 3) * sizeof(*data));
    for (int32_t y = 0; y < img.height; ++y) {
        for (int32_t x = 0; x < img.width; ++x) {
            Color c = GetImageColor(img, x, y);
            isize_t idx = Idx_2d_to_1d(Vec2i(x, y), img.width);

            data[idx * 3 + 0] = c.r;
            data[idx * 3 + 1] = c.g;
            data[idx * 3 + 2] = c.b;
        }
    }

    return data;
#endif
}

struct Tx_TexVec Tx_load_things(void)
{
    struct Tx_TexVec texs = Tx_TexVec();

    // maybe a little wasteful but we're probably not gonna need too many
    // textures

    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "bucket.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "bucket.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "bucket.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "bucket.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "knight_0.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "knight_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "knight_2.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "knight_1.png"));
    Tx_mirror_hor(Tx_TexVec_back_ptr(&texs));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_0.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_0.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_0.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_0.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "death_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "blood_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "blood_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "blood_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "blood_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "wall_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "wall_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "wall_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "wall_particle.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "shotgun_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "shotgun_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "shotgun_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "shotgun_1.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "enemy_fireball.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "enemy_fireball.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "enemy_fireball.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "enemy_fireball.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "invisible.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "invisible.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "invisible.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "invisible.png"));

    return texs;
}
