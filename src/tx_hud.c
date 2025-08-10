#include "tx_hud.h"
#include "isize.h"
#include "macros.h"
#include "math_vals.h"
#include "r_hud.h"
#include "random.h"
#include "tx_tex.h"
#include <math.h>

struct Tx_HudTexs Tx_HudTexs(void)
{
    struct Tx_HudTexs ret;
    ret.main = Tx_Tex(TX_HUD_TEX_DIR "hud.png");
    ret.faces[0] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_0.png");
    ret.faces[1] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_1.png");
    ret.faces[2] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_1.png");
    Tx_mirror_hor(&ret.faces[2]);
    ret.cur_face = 0;
    ret.update_face_cd = TX_HUD_MAX_FACE_CD;
    ret.guns[0][0] = Tx_Tex(TX_HUD_TEX_DIR "pistol.png");
    ret.guns[1][0] = Tx_Tex(TX_HUD_TEX_DIR "pistol_1.png");
    ret.guns[0][1] = Tx_Tex(TX_HUD_TEX_DIR "shotgun.png");
    ret.guns[1][1] = Tx_Tex(TX_HUD_TEX_DIR "shotgun_1.png");
    ret.gun_move_t = 0.f;
    return ret;
}

void Tx_HudTexs_deinit(struct Tx_HudTexs *self)
{
    for (isize_t i = 0; i < S_ARR_LEN(self->faces); ++i)
        Tx_Tex_deinit(&self->faces[i]);
    for (isize_t j = 0; j < S_ARR_LEN(self->guns); ++j)
        for (isize_t i = 0; i < S_ARR_LEN(self->guns[j]); ++i)
            Tx_Tex_deinit(&self->guns[j][i]);
    Tx_Tex_deinit(&self->main);
}

static void update_gun_sway(struct Tx_HudTexs *self, float delta_time,
                            bool player_moved)
{
    if (player_moved ||
        fmodf(self->gun_move_t, MATH_PI / R_GUN_SWAY_SPEED) >= delta_time * 2.f)
        self->gun_move_t += delta_time;
}

void Tx_update_hud(struct Tx_HudTexs *self, float delta_time, bool player_moved)
{
    update_gun_sway(self, delta_time, player_moved);

    if (self->update_face_cd > 0.f) {
        self->update_face_cd -= delta_time;
    } else {
        self->cur_face = RNG_in_range(0, S_ARR_LEN(self->faces) - 1);
        self->update_face_cd = (float)RNG_gen() / RNG_MAX * TX_HUD_MAX_FACE_CD;
    }
}
