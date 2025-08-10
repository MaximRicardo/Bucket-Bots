#include "r_hud.h"
#include "color.h"
#include "isize.h"
#include "p_player.h"
#include "r_def.h"
#include "r_frame.h"
#include "r_io.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include <math.h>
#include <stdint.h>

static struct Vec2i gun_t_to_offset(float t)
{
    t *= R_GUN_SWAY_SPEED;
    struct Vec2 off = Vec2(sinf(t) / 2.f, fabsf(cosf(t)));
    return Vec2i(off.x / 10.f * R_scr_width, off.y / 10.f * R_scr_height);
}

void R_render_hud(struct R_Frame *frame, const struct Tx_HudTexs *texs,
                  const struct P_Player *player)
{
    // magic numbers go brrr

    int32_t hud_y = R_scr_height - texs->main.height;

    struct Vec2i gun_sway = gun_t_to_offset(texs->gun_move_t);
    isize_t gun_frame = player->shoot_cd > 0.f ? 1 : 0;
    Tx_render(
        &texs->guns[gun_frame][player->gun], frame,
        Vec2i_add(Vec2i(160 - texs->guns[gun_frame][player->gun].width / 2,
                        hud_y - texs->guns[gun_frame][player->gun].height),
                  gun_sway),
        Vec2(1.f, 1.f));

    Tx_render(&texs->main, frame, Vec2i(0, hud_y), Vec2(1.f, 1.f));
    Tx_render(&texs->faces[texs->cur_face], frame,
              Vec2i(160 - texs->faces[texs->cur_face].width / 2, hud_y + 3),
              Vec2(1.f, 1.f));

    R_txt_color = ColorRGBA_no_a(0xdc, 0x14, 0x3c);

    R_txt_cursor = Vec2i(32, 181);
    R_printf(frame, "%d", player->health);
    R_txt_cursor = Vec2i(32 + 34 - 1, 181);
    R_printf(frame, "%d", player->armor);

    R_txt_cursor = Vec2i(230, 181);
    R_txt_color = ColorRGBA_no_a(255, 255, 0);
    R_printf(frame, "1 ");
    R_txt_color = player->has_shotgun ? ColorRGBA_no_a(255, 255, 0)
                                      : ColorRGBA_no_a(0xdc, 0x14, 0);
    R_printf(frame, "2 ");
}
