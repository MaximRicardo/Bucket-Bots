#pragma once

#include "isize.h"
#include "p_player.h"
#include "r_frame.h"
#include "vec3.h"
#include "vector.h"

struct M_Thing {

    struct Vec3 pos; // the middle of the thing
    float yaw;

    struct Vec2 size;

    isize_t tex;
};

struct M_Thing M_Thing(struct Vec3 pos, struct Vec2 size, isize_t tex);
void M_render_thing(const struct M_Thing *self, const struct P_Player *player,
                    struct R_Frame *frame, const struct Tx_Tex *texs);

VECTORIMPL_CREATE_STRUCT(M_ThingVec, struct M_Thing);
DECLARE_VECTORIMPL_FUNCS(M_ThingVec, struct M_Thing)
