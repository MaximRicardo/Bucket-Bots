#include "m_load.h"
#include "m_mover.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "p_player.h"
#include "r_bsp.h"
#include "r_frame.h"
#include "screen.h"
#include "t_ticks.h"
#include "tx_tex.h"
#include "vec3.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct Screen scr = Screen("Game");
    struct R_Frame frame = R_Frame();

    struct P_Player player =
        P_Player(Vec3(0.f, 0.f, 0.f), 0.f, Math_deg_2_rad(90.f), 10.f, 3.f);

    struct Tx_TexVec texs = Tx_TexVec();
    // NOTE: DO NOT RESIZE THIS ARRAY AFTER LOADING THE MAP!
    // TODO: make this a fixed array instead of a vec
    struct M_SectorVec sects = M_SectorVec();
    M_load("../resources/testmap.txt", &sects, &texs);

    printf("creating BSP\n");
    struct R_BSP bsp = R_BSP(&sects);
    printf("BSP depth = %" ISIZE_FMT "\n", R_highest_depth(&bsp));

    struct M_MoverVec movers = M_MoverVec();

    long long prev_time = T_get_ms_tick();
    while (!Scr_should_close(&scr)) {
        float delta_time = (float)(T_get_ms_tick() - prev_time) / 1000.f;
        if (delta_time < 0.001f) // millisecond accuracy limit
            continue;
        prev_time = T_get_ms_tick();

        R_clear_frame(&frame);

        struct M_Sector *player_sect =
            R_get_point_sector(&bsp, Vec3_to_Vec2(player.pos));
        if (player_sect)
            player.pos.z = player_sect->bottom + 1.5f;

        P_handle_input(&player, delta_time, &bsp, &movers);
        M_run_movers(&movers, delta_time);

        R_render_bsp(&bsp, &player, &frame, &texs);

        Scr_update(&scr, frame.pixels);
    }

    M_MoverVec_deinit(&movers, NULL);
    R_BSP_deinit(&bsp);
    M_SectorVec_deinit(&sects, M_Sector_deinit);
    Tx_TexVec_deinit(&texs, Tx_Tex_deinit);
    R_Frame_deinit(&frame);
    Screen_deinit(&scr);
    return 0;
}
