#include "r_menu.h"
#include "color.h"
#include "r_frame.h"
#include "r_io.h"
#include "vec2i.h"

void R_render_menu(const struct Mn_MenuInfo *info, struct R_Frame *frame,
                   const struct P_Player *player)
{
    R_txt_cursor = Vec2i(0, 0);
    R_txt_color = ColorRGBA_no_a(255, 255, 255);

    bool dead = player->health <= 0;

    if (dead)
        R_printf(frame, "Game Over\n\n");
    else
        R_printf(frame, "Bucket Bots\n\n");

    if (dead)
        R_printf(frame, "Restart");
    else
        R_printf(frame, "Play");

    if (info->selected == 0)
        R_printf(frame, " []\n");
    else
        R_printf(frame, "\n");
}
