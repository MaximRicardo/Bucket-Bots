#include "tx_load.h"
#include "tx_tex.h"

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
