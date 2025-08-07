#include "m_thing.h"
#include "idx_index.h"
#include "isize.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "math_plane.h"
#include "p_player.h"
#include "r_bsp.h"
#include "r_def.h"
#include "r_lighting.h"
#include "r_palette.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include "vec3.h"
#include <math.h>
#include <stdint.h>

#define BUCKET_SIZE Vec2(1.f, 1.f)

static bool pickup_bucket(struct M_Thing *self, struct P_Player *player)
{
    if (player->armor >= player->max_armor)
        return true;

    self->disabled = true;
    player->armor = MATH_MIN(player->armor + 25, player->max_armor);
    return true;
}

struct M_ThingAttribs M_ThingAttribs(enum M_ThingType type)
{
    struct M_ThingAttribs ret;

    switch (type) {

    case M_BUCKET_THING:
        ret.size = BUCKET_SIZE;
        ret.tex = 0;
        ret.has_gravity = true;
        ret.pickup = pickup_bucket;
        break;
    }

    return ret;
}

struct M_Thing M_Thing(struct Vec3 pos, enum M_ThingType type)
{
    struct M_Thing ret;
    ret.pos = pos;
    ret.yaw = 0.f;
    ret.disabled = false;
    ret.type = type;
    ret.attribs = M_ThingAttribs(ret.type);
    return ret;
}

static struct Vec2i nscr_to_scr(struct Vec2 nscr)
{
    return Vec2i((1.f + nscr.x) * R_scr_width / 2.f,
                 (1.f - nscr.y) * R_scr_height / 2.f);
}

static void thing_scr_pos(const struct M_Thing *self,
                          const struct P_Player *player, struct Vec2i *pos_scr,
                          struct Vec2i *size_scr)
{
    // world space -> cam space
    struct Vec3 pos_cam =
        Vec3_rot_z(Vec3_sub(self->pos, player->pos), player->yaw);

    struct Vec2 mult =
        Vec2(1.f / tanf(player->hfov / 2.f), 1.f / tanf(player->vfov / 2.f));

    // cam space -> norm scr space
    struct Vec2 pos_nscr =
        Vec2_div(Vec2_mul_v(Vec2(pos_cam.x, pos_cam.z), mult), pos_cam.y);
    struct Vec2 size_nscr = Vec2_div(self->attribs.size, pos_cam.y);

    // norm scr space -> scr space
    *pos_scr = nscr_to_scr(pos_nscr);
    *size_scr =
        Vec2_to_Vec2i(Vec2_mul_v(size_nscr, Vec2(R_scr_width / 2.f * mult.x,
                                                 R_scr_height / 2.f * mult.y)));
}

static void render_px(struct Vec2i px, struct Vec2 tx_pos,
                      const struct Tx_Tex *tex, struct R_Frame *frame,
                      float depth, const struct M_Sector *sect)
{
    isize_t idx = Idx_2d_to_1d(px, R_scr_width);
    if (frame->px_depths[idx] <= depth)
        return;
    frame->px_depths[idx] = depth;

    struct Vec2i phys_tx = Tx_norm_to_phys(tex, tx_pos);
    isize_t txl = Idx_2d_to_1d(phys_tx, tex->width);

    if (tex->texels[txl] != R_TRANSPARENT_IDX)
        frame->pixels[idx] =
            R_cur_palette[R_apply_lighting(tex->texels[txl], depth, sect)];
}

void M_render_thing(const struct M_Thing *self, const struct P_Player *player,
                    struct R_Frame *frame, const struct Tx_Tex *texs,
                    const struct R_BSP *bsp)
{
    const struct M_Sector *sect =
        R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect)
        return;

    struct Math_Plane plr_plane = Math_player_plane(player);
    float depth = Math_signed_perp_dist(&plr_plane, Vec3_to_Vec2(self->pos));
    if (depth < R_y_near)
        return;

    struct Vec2i pos, size;
    thing_scr_pos(self, player, &pos, &size);

    int32_t start_x = pos.x - size.x / 2;
    int32_t end_x = pos.x + size.x / 2;
    int32_t start_y = pos.y - size.y / 2;
    int32_t end_y = pos.y + size.y / 2;
    for (int32_t y = start_y; y <= end_y; ++y) {
        if (y < 0 || y >= R_scr_height)
            continue;
        float t_y =
            start_y == end_y ? 0.f : Math_norm_dist_i32(start_y, end_y, y);

        for (int32_t x = start_x; x <= end_x; ++x) {
            if (x < 0 || x >= R_scr_width)
                continue;
            float t_x =
                start_x == end_x ? 0.f : Math_norm_dist_i32(start_x, end_x, x);

            render_px(Vec2i(x, y), Vec2(t_x, t_y), &texs[self->attribs.tex],
                      frame, depth, sect);
        }
    }
}

static void apply_gravity(struct M_Thing *self, const struct R_BSP *bsp)
{
    // TODO: actually implement this properly

    struct M_Sector *sect = R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect)
        return;

    self->pos.z = sect->bottom + self->attribs.size.y / 2.f;
}

void M_update_thing(struct M_Thing *self, const struct R_BSP *bsp)
{
    if (self->attribs.has_gravity)
        apply_gravity(self, bsp);
}

void M_update_things(struct M_ThingVec *things, const struct R_BSP *bsp)
{
    for (isize_t i = 0; i < things->size; ++i)
        M_update_thing(&things->elems[i], bsp);
}

DEFINE_VECTORIMPL_FUNCS(M_ThingVec, struct M_Thing)
