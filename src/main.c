#include "m_sector.h"
#include "m_wall.h"
#include "p_player.h"
#include "r_frame.h"
#include "screen.h"
#include "t_ticks.h"
#include "vec2.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct Screen scr = Scr_init("Game");
    struct R_Frame frame = R_init_frame();

    struct P_Player player = (struct P_Player){
        .pos = (struct Vec3){.x = 0.f, .y = 0.f, .z = 0.f},
        .yaw = 0.f,
    };

    struct M_Sector sector = M_init_sector(-1.f, 1.f);
    M_WallVec_push_back(&sector.walls,
                        (struct M_Wall){
                            .start = (struct Vec2){.x = -1.f, .y = 1.f},
                            .end = (struct Vec2){.x = 1.f, .y = 1.f},
                        });

    long long prev_time = T_get_ms_tick();
    while (!Scr_should_close(&scr)) {
        float delta_time = (float)(T_get_ms_tick() - prev_time) / 1000.f;
        if (delta_time < 0.001f) // millisecond accuracy limit
            continue;
        prev_time = T_get_ms_tick();

        printf("dt = %f\n", delta_time);

        R_clear_frame(&frame);

        P_handle_input(&player, delta_time);

        M_render_wall(&sector.walls.elems[0], &sector, &player, &frame);

        Scr_update(&scr, frame.pixels);
    }

    M_deinit_sector(&sector);
    R_deinit_frame(&frame);
    Scr_deinit(&scr);
    return 0;
}
