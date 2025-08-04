#include "m_wall.h"
#include "idx_index.h"
#include "isize.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "r_def.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec3.h"
#include "vector.h"
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// where a line intersects with the Y near plane
static struct Vec2 line_near_intersection(struct Vec2 start, struct Vec2 end,
                                          float *t)
{
    struct Vec2 p_normal = Vec2(0.f, 1.f);
    float d = R_y_near;

    float ad = Vec2_dot(start, p_normal);
    float bd = Vec2_dot(end, p_normal);
    *t = (d - ad) / (bd - ad);
    struct Vec2 line_dir = Vec2_sub(end, start);
    return Vec2_add(start, Vec2_mul(line_dir, *t));
}

// returns false is the entire wall is behind the near clipping plane
static bool clip_wall_w_near(struct Vec2 *start, struct Vec2 *end,
                             float *start_tex_x)
{
    bool start_behind = start->y < R_y_near;
    bool end_behind = end->y < R_y_near;

    if (start_behind && end_behind)
        return false;

    if (start_behind) {
        float t;
        float old_len = Vec2_dist(*start, *end);
        *start = line_near_intersection(*start, *end, &t);
        *start_tex_x += old_len * t;
    } else if (end_behind) {
        float t;
        *end = line_near_intersection(*start, *end, &t);
    }

    return true;
}

static float nscr_x_to_scr(float x)
{
    return (1.f + x) * R_scr_width / 2.f;
}

static float nscr_y_to_scr(float y)
{
    // y is inverted cuz y points down in scr space instead of up.
    return (1.f - y) * R_scr_height / 2.f;
}

// wall is the wall the column belongs to.
static void render_column(int32_t x, int32_t bottom, int32_t top,
                          float bottom_cam, float top_cam, float tex_x,
                          const struct Tx_Tex *tex, const struct M_Wall *wall,
                          struct R_Frame *frame)
{
    if (x < 0 || x >= R_scr_width)
        return;

    int32_t height = bottom - top;
    float height_cam = top_cam - bottom_cam;

    float tex_y = wall->tex_offset.y / wall->tex_scale.y;
    // formula fresh from my ass
    float n_tex_repeats = height_cam / wall->tex_scale.y;
    float tex_y_inc = n_tex_repeats / height;
    if (!wall->start_tex_at_top) {
        tex_y += tex_y_inc * height;
        tex_y_inc *= -1.f;
    }

    for (int32_t y = top; y <= bottom; ++y, tex_y += tex_y_inc) {
        if (y < 0)
            continue;
        else if (y >= R_scr_height)
            break;

        float tiled_tex_y = fmodf(tex_y, 1.f);
        if (!wall->start_tex_at_top)
            tiled_tex_y = 1.f - tiled_tex_y;

        struct Vec2i phys_tex_p =
            Tx_norm_to_phys(tex, Vec2(tex_x, tiled_tex_y));
        isize_t txl_idx = Idx_2d_to_1d(phys_tex_p, tex->width);
        assert(txl_idx < Tx_n_texels(tex));
        assert(txl_idx >= 0);

        isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
        assert(idx < R_n_pixels());
        assert(idx >= 0);

        frame->pixels[idx] = tex->texels[txl_idx];
    }
}

struct M_Wall M_Wall(struct Vec2 start, struct Vec2 end, isize_t tex,
                     struct Vec2 tex_offset, struct Vec2 tex_scale)
{
    struct M_Wall ret;
    ret.start = start;
    ret.end = end;
    ret.tex = tex;
    ret.tex_offset = tex_offset;
    ret.tex_scale = tex_scale;
    ret.start_tex_at_top = false;
    return ret;
}

// TODO: divide this into smaller functions
void M_render_wall(const struct M_Wall *wall, const struct M_Sector *parent,
                   const struct P_Player *player, struct R_Frame *frame,
                   const struct Tx_Tex *texs)
{
    struct Vec2 ppos_2d = Vec3_to_Vec2(player->pos);

    float start_tex_x = 0.f;

    // world space -> cam space
    struct Vec2 start_cam =
        Vec2_rotate(Vec2_sub(wall->start, ppos_2d), player->yaw);
    struct Vec2 end_cam =
        Vec2_rotate(Vec2_sub(wall->end, ppos_2d), player->yaw);
    float bottom_cam = parent->bottom - player->pos.z;
    float top_cam = parent->top - player->pos.z;
    if (!clip_wall_w_near(&start_cam, &end_cam, &start_tex_x))
        return;

    float end_tex_x = start_tex_x + Vec2_dist(end_cam, start_cam);

    float x_mult = 1.f / tanf(player->hfov / 2.f);
    float y_mult = 1.f / tanf(player->vfov / 2.f);

    // cam space -> norm scr space
    float start_x_nscr = start_cam.x * x_mult / start_cam.y;
    float end_x_nscr = end_cam.x * x_mult / end_cam.y;
    float start_bottom_nscr = bottom_cam * y_mult / start_cam.y;
    float start_top_nscr = top_cam * y_mult / start_cam.y;
    float end_bottom_nscr = bottom_cam * y_mult / end_cam.y;
    float end_top_nscr = top_cam * y_mult / end_cam.y;

    // norm scr space -> scr space
    int32_t start_x = nscr_x_to_scr(start_x_nscr);
    int32_t end_x = nscr_x_to_scr(end_x_nscr);
    int32_t start_bottom = nscr_y_to_scr(start_bottom_nscr);
    int32_t start_top = nscr_y_to_scr(start_top_nscr);
    int32_t end_bottom = nscr_y_to_scr(end_bottom_nscr);
    int32_t end_top = nscr_y_to_scr(end_top_nscr);

    for (int32_t x = start_x; x <= end_x; ++x) {
        float t = (float)(x - start_x) / MATH_MAX(end_x - start_x, 1);
        float depth = 1.f / Math_mix(1.f / start_cam.y, 1.f / end_cam.y, t);
        int32_t col_bottom = Math_mix(start_bottom, end_bottom, t);
        int32_t col_top = Math_mix(start_top, end_top, t);
        float tex_x = fmodf(
            (Math_mix(start_tex_x / start_cam.y, end_tex_x / end_cam.y, t) *
                 depth +
             wall->tex_offset.x) /
                wall->tex_scale.x,
            1.f);
        render_column(x, col_bottom, col_top, bottom_cam, top_cam, tex_x,
                      &texs[wall->tex], wall, frame);
    }
}

DEFINE_VECTORIMPL_FUNCS(M_WallVec, struct M_Wall)
