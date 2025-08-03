#include "m_sector.h"
#include "m_wall.h"
#include "p_player.h"
#include "r_frame.h"
#include "screen.h"
#include "vec2.h"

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

    while (!Scr_should_close(&scr)) {
        R_clear_frame(&frame);

        P_handle_input(&player);

        M_render_wall(&sector.walls.elems[0], &sector, &player, &frame);

        Scr_update(&scr, frame.pixels);
    }

    M_deinit_sector(&sector);
    R_deinit_frame(&frame);
    Scr_deinit(&scr);
    return 0;
}
