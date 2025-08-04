#include "isize.h"
#include "m_sector.h"
#include "m_wall.h"
#include "math_funcs.h"
#include "p_player.h"
#include "r_frame.h"
#include "screen.h"
#include "t_ticks.h"
#include "tx_tex.h"
#include "vec2.h"
#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct Screen scr = Screen("Game");
    struct R_Frame frame = R_Frame();

    struct P_Player player =
        P_Player(Vec3(0.f, 0.f, 0.f), 0.f, Math_deg_2_rad(90.f));

    struct Tx_TexVec texs = Tx_TexVec();
    Tx_TexVec_push_back(&texs, Tx_Tex("../resources/img.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex("../resources/floor.png"));
    Tx_TexVec_push_back(&texs, Tx_Tex("../resources/ceiling.png"));

    struct M_Sector sector = M_Sector(-0.5f, 1.f, 1, 2);
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(-1.f, 1.f), Vec2(1.f, 1.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls, M_Wall(Vec2(1.f, 1.f), Vec2(2.f, 0.f), 0,
                                              Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(2.f, 0.f), Vec2(2.f, -1.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(2.f, -1.f), Vec2(1.f, -2.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(1.f, -2.f), Vec2(-1.f, -2.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(-1.f, -2.f), Vec2(-2.f, -1.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(-2.f, -1.f), Vec2(-2.f, 1.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));
    M_WallVec_push_back(&sector.walls,
                        M_Wall(Vec2(-2.f, 1.f), Vec2(-1.f, 1.f), 0,
                               Vec2(0.f, 0.f), Vec2(1.f, 1.f)));

    long long prev_time = T_get_ms_tick();
    while (!Scr_should_close(&scr)) {
        float delta_time = (float)(T_get_ms_tick() - prev_time) / 1000.f;
        if (delta_time < 0.001f) // millisecond accuracy limit
            continue;
        prev_time = T_get_ms_tick();

        printf("fps = %f\n", 1.f / delta_time);

        R_clear_frame(&frame);

        P_handle_input(&player, delta_time);

        for (isize_t i = 0; i < sector.walls.size; ++i) {
            M_render_wall(&sector.walls.elems[i], &sector, &player, &frame,
                          texs.elems);
        }

        Scr_update(&scr, frame.pixels);
    }

    M_Sector_deinit(&sector);
    Tx_TexVec_deinit(&texs, Tx_Tex_deinit);
    R_Frame_deinit(&frame);
    Screen_deinit(&scr);
    return 0;
}
