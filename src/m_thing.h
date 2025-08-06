#pragma once

#include "isize.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec3.h"
#include "vector.h"

struct P_Player;

enum M_ThingType {

    M_BUCKET_THING, // This, is a bucket.
                    // Dear God..

};

struct M_Thing {

    struct Vec3 pos; // the middle of the thing
    float yaw;

    enum M_ThingType type;

    // type dependent attributes:
    // not memory efficient but luckly this game isn't gonna be played on
    // systems with like 2 bytes of ram.
    isize_t tex;
    struct Vec2 size;
};

struct M_Thing M_Thing(struct Vec3 pos, enum M_ThingType type);
void M_render_thing(const struct M_Thing *self, const struct P_Player *player,
                    struct R_Frame *frame, const struct Tx_Tex *texs);

VECTORIMPL_CREATE_STRUCT(M_ThingVec, struct M_Thing);
DECLARE_VECTORIMPL_FUNCS(M_ThingVec, struct M_Thing)
