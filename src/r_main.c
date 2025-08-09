#include "r_main.h"
#include "isize.h"
#include "m_thing.h"
#include "r_bsp.h"
#include "r_hud.h"
#include "tx_hud.h"
#include "tx_tex.h"

void R_render_world(const struct P_Player *player, struct R_Frame *frame,
                    const struct Tx_TexVec *texs,
                    const struct Tx_TexVec *thing_texs,
                    const struct Tx_HudTexs *hud, const struct R_BSP *bsp,
                    const struct M_ThingVec *things)
{
    R_render_bsp(bsp, player, frame, texs);

    for (isize_t i = 0; i < things->size; ++i) {
        if (things->elems[i].disabled && !things->elems[i].dead)
            continue;
        M_render_thing(&things->elems[i], player, frame, thing_texs->elems,
                       bsp);
    }

    R_render_hud(frame, hud, player);
}
