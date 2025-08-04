#pragma once

#include "isize.h"
#include "p_player.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vector.h"
#include <stdbool.h>

struct M_Sector;

struct M_Wall {

    struct Vec2 start;
    struct Vec2 end;

    isize_t tex;
    struct Vec2 tex_offset;
    struct Vec2 tex_scale;
    bool start_tex_at_top; // defaults to false
};

struct M_Wall M_Wall(struct Vec2 start, struct Vec2 end, isize_t tex,
                     struct Vec2 tex_offset, struct Vec2 tex_scale);

void M_render_wall(const struct M_Wall *wall, const struct M_Sector *parent,
                   const struct P_Player *player, struct R_Frame *frame,
                   const struct Tx_Tex *texs);

VECTORIMPL_CREATE_STRUCT(M_WallVec, struct M_Wall);
DECLARE_VECTORIMPL_FUNCS(M_WallVec, struct M_Wall)
