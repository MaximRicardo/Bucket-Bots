#include "tx_hud.h"
#include "isize.h"
#include "macros.h"
#include "random.h"
#include "tx_tex.h"

struct Tx_HudTexs Tx_HudTexs(void)
{
    struct Tx_HudTexs ret;
    ret.main = Tx_Tex(TX_HUD_TEX_DIR "hud.png");
    ret.faces[0] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_0.png");
    ret.faces[1] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_1.png");
    ret.faces[2] = Tx_Tex(TX_HUD_TEX_DIR "hud_face_1.png");
    Tx_mirror_hor(&ret.faces[2]);
    ret.cur_face = 2;
    ret.update_face_cd = TX_HUD_MAX_FACE_CD;
    return ret;
}

void Tx_HudTexs_deinit(struct Tx_HudTexs *self)
{
    for (isize_t i = 0; i < S_ARR_LEN(self->faces); ++i)
        Tx_Tex_deinit(&self->faces[i]);
    Tx_Tex_deinit(&self->main);
}

void Tx_update_hud(struct Tx_HudTexs *self, float delta_time)
{
    if (self->update_face_cd > 0.f) {
        self->update_face_cd -= delta_time;
    } else {
        self->cur_face = RNG_in_range(0, S_ARR_LEN(self->faces) - 1);
        self->update_face_cd = (float)RNG_gen() / RNG_MAX * TX_HUD_MAX_FACE_CD;
    }
}
