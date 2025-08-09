#include "color.h"
#include "isize.h"
#include "m_load.h"
#include "m_mover.h"
#include "m_sector.h"
#include "m_thing.h"
#include "math_funcs.h"
#include "p_input.h"
#include "p_player.h"
#include "r_bsp.h"
#include "r_frame.h"
#include "r_io.h"
#include "r_main.h"
#include "r_palette.h"
#include "screen.h"
#include "t_ticks.h"
#include "tx_hud.h"
#include "tx_load.h"
#include "tx_tex.h"
#include "vec2i.h"
#include "vec3.h"
#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

static void reload_map(struct M_SectorVec *sects, struct Tx_TexVec *texs,
                       struct M_ThingVec *things, struct R_BSP *bsp)
{
    R_BSP_deinit(bsp);
    M_SectorVec_deinit(sects, M_Sector_deinit);
    *sects = M_SectorVec();
    Tx_TexVec_deinit(texs, Tx_Tex_deinit);
    *texs = Tx_TexVec();
    M_ThingVec_deinit(things, NULL);
    *things = M_ThingVec();

    struct P_Player dummy_player;
    M_load("../resources/m1.txt", sects, texs, things, &dummy_player);

    *bsp = R_BSP(sects);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct Screen scr = Screen("Game");
    struct R_Frame frame = R_Frame();

    struct P_Player player =
        P_Player(Vec3(0.f, 0.f, 0.f), 0.f, Math_deg_2_rad(90.f),
                 P_PLAYER_MASS * 1.5f, P_PLAYER_MASS * 1.3f, 3.);

    struct Tx_TexVec texs = Tx_TexVec();
    struct Tx_TexVec thing_texs = Tx_load_things();
    struct Tx_HudTexs hud = Tx_HudTexs();

    struct M_ThingVec things = M_ThingVec();

    // NOTE: DO NOT RESIZE THIS ARRAY OUTSIDE OF LOADING THE MAP!
    // TODO: make this a fixed array instead of a vec
    struct M_SectorVec sects = M_SectorVec();
    M_load("../resources/m1.txt", &sects, &texs, &things, &player);

    M_ThingVec_push_back(&things,
                         M_Thing(Vec3(0.f, -3.f, 0.f), M_KNIGHT_THING));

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

        if (P_key_pressed(P_KEY_R))
            reload_map(&sects, &texs, &things, &bsp);

        M_update_sectors(&sects);
        P_update(&player, delta_time, &bsp, &things, &movers);
        M_update_things(&things, &player, &bsp, delta_time);
        Tx_update_hud(&hud, delta_time, player.moved);
        M_run_movers(&movers, delta_time);
        R_update_palette(delta_time);

        R_render_world(&player, &frame, &texs, &thing_texs, &hud, &bsp,
                       &things);

        R_txt_color = ColorRGBA_no_a(255, 255, 255);
        R_txt_cursor = Vec2i(0, 0);
        R_printf(&frame, "fps = %f\n", 1.f / delta_time);
        R_printf(&frame, "pos = (%f, %f)\n", player.pos.x, player.pos.y);
        R_printf(&frame, "n things = %" ISIZE_FMT "\n", things.size);

        Scr_update(&scr, frame.pixels);
    }

    M_ThingVec_deinit(&things, NULL);
    M_MoverVec_deinit(&movers, NULL);
    R_BSP_deinit(&bsp);
    M_SectorVec_deinit(&sects, M_Sector_deinit);
    Tx_HudTexs_deinit(&hud);
    Tx_TexVec_deinit(&thing_texs, Tx_Tex_deinit);
    Tx_TexVec_deinit(&texs, Tx_Tex_deinit);
    R_Frame_deinit(&frame);
    Screen_deinit(&scr);
    return 0;
}
