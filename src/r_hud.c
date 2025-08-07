#include "r_hud.h"
#include "p_player.h"
#include "r_def.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"

void R_render_hud(struct R_Frame *frame, const struct Tx_HudTexs *texs,
                  const struct P_Player *player)
{
    // will be used eventually
    (void)player;

    Tx_render(&texs->main, frame, Vec2i(0, R_scr_height - texs->main.height),
              Vec2(1.f, 1.f));
}
