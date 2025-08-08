#include "r_hud.h"
#include "color.h"
#include "p_player.h"
#include "r_def.h"
#include "r_frame.h"
#include "r_io.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include <stdint.h>

void R_render_hud(struct R_Frame *frame, const struct Tx_HudTexs *texs,
                  const struct P_Player *player)
{
    // magic numbers go brrr

    int32_t hud_y = R_scr_height - texs->main.height;
    Tx_render(&texs->main, frame, Vec2i(0, hud_y), Vec2(1.f, 1.f));
    Tx_render(&texs->faces[texs->cur_face], frame,
              Vec2i(160 - texs->faces[0].width / 2, hud_y + 3), Vec2(1.f, 1.f));

    R_txt_color = ColorRGBA_no_a(0xdc, 0x14, 0x3c);

    R_txt_cursor = Vec2i(32, 181);
    R_printf(frame, "%d", player->health);
    R_txt_cursor = Vec2i(32 + 34 - 1, 181);
    R_printf(frame, "%d", player->armor);
}
