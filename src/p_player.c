#include "p_player.h"
#include "p_input.h"

void P_handle_input(struct P_Player *self)
{
    float mov_dist = 0.05f;
    float rot_dist = 0.05f;

    if (P_key_down(P_KEY_W))
        self->pos.y += mov_dist;
    if (P_key_down(P_KEY_S))
        self->pos.y -= mov_dist;
    if (P_key_down(P_KEY_A))
        self->pos.x -= mov_dist;
    if (P_key_down(P_KEY_D))
        self->pos.x += mov_dist;

    if (P_key_down(P_KEY_LEFT))
        self->yaw -= rot_dist;
    if (P_key_down(P_KEY_RIGHT))
        self->yaw += rot_dist;
}
