#include "m_wall.h"
#include "err_funcs.h"
#include "idx_index.h"
#include "isize.h"
#include "m_sector.h"
#include "math_funcs.h"
#include "math_plane.h"
#include "r_bsp.h"
#include "r_def.h"
#include "r_frame.h"
#include "r_lighting.h"
#include "r_palette.h"
#include "r_visplane.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include "vec3.h"
#include "vector.h"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#define PORTAL_WIDTH_EPSILON 0.01f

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

static float scr_x_to_nscr(int32_t x)
{
    return ((float)x / R_scr_width - 0.5f) * 2.f;
}

static float scr_y_to_nscr(int32_t y)
{
    return -((float)y / R_scr_height - 0.5f) * 2.f;
}

static struct Vec3 flat_coords_to_world_coords(float flat_height,
                                               const struct P_Player *camera,
                                               struct Vec2i scr_pos)
{
    // works by casting a ray from the camera to the flat.

    if (scr_pos.y == R_scr_height / 2)
        return Vec3(0.f, 0.f, 0.f);

    float x_mult = tanf(camera->hfov / 2.f);
    float y_mult = tanf(camera->vfov / 2.f);

    struct Vec2 nscr_pos =
        Vec2(scr_x_to_nscr(scr_pos.x), scr_y_to_nscr(scr_pos.y));
    struct Vec3 ray_dir =
        Vec3_normalize(Vec3(nscr_pos.x * x_mult, 1.f, nscr_pos.y * y_mult));
    float ray_dir_height = ray_dir.z;

    float t = (flat_height - camera->pos.z) / ray_dir_height;
    struct Vec3 hit_p_cam = Vec3_mul(ray_dir, t);
    struct Vec3 hit_p_wrld =
        Vec3_add(Vec3_rot_z(hit_p_cam, -camera->yaw), camera->pos);
    return hit_p_wrld;
}

#if 0 // ABANDONED TO THE MISTS OF TIME!!!
      // absolutely elite ball knowledge

// draws a vertical slice of a flat surface
static void render_flat_column(int32_t x, int32_t bottom, int32_t top,
                               struct R_Frame *frame,
                               const struct P_Player *camera, float flat_height,
                               const struct Tx_Tex *tex,
                               const struct M_Sector *parent)
{
    assert(bottom >= top);
    if (x < 0 || x >= R_scr_width)
        return;

    struct Math_Plane cam_p = Math_player_plane(camera);

    if (tex->is_sky)
        flat_height += R_SKY_HEIGHT_BOOST;

    for (int32_t y = top; y <= bottom; ++y) {
        if (y < 0)
            continue;
        else if (y >= R_scr_height)
            break;

        struct Vec3 wrld_pos =
            flat_coords_to_world_coords(flat_height, camera, Vec2i(x, y));
        if (tex->is_sky)
            wrld_pos = Vec3_div(Vec3_sub(wrld_pos, camera->pos),
                                R_SKY_HEIGHT_BOOST * 10.f);
        float depth = Math_perp_dist(&cam_p, Vec3_to_Vec2(wrld_pos));

        struct Vec2 tex_p =
            Vec2(fabsf(fmodf(wrld_pos.x, 1.f)), fabsf(fmodf(wrld_pos.y, 1.f)));
        struct Vec2i phys_tex_p = Tx_norm_to_phys(tex, tex_p);
        isize_t txl_idx = Idx_2d_to_1d(phys_tex_p, tex->width);
        assert(txl_idx < Tx_n_texels(tex) && txl_idx >= 0);

        isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
        assert(idx < R_n_pixels() && idx >= 0);

        if (frame->px_depths[idx] != FLT_MAX)
            continue;
        frame->px_depths[idx] = depth;

        // the sky doesn't get depth fog
        isize_t c = tex->is_sky
                        ? tex->texels[txl_idx]
                        : R_apply_lighting(tex->texels[txl_idx], depth, parent);

        frame->pixels[idx] = R_cur_palette[c];
    }
}
#endif

// wall is the wall the column belongs to.
static void render_column(int32_t x, int32_t bottom, int32_t top,
                          float bottom_cam, float top_cam, float tex_x,
                          const struct Tx_Tex *tex, const struct M_Wall *wall,
                          struct R_Frame *frame, float depth)
{
    if (bottom < top)
        return;
    if (x < 0 || x >= R_scr_width)
        return;
    if (bottom < 0 || top >= R_scr_height)
        return;

    int32_t height = bottom - top;
    float height_cam = top_cam - bottom_cam;

    float tex_y = wall->tex_offset.y / wall->tex_scale.y;
    // formula fresh from my ass
    float n_tex_repeats = height_cam / wall->tex_scale.y;
    float tex_y_inc = height == 0 ? 0 : n_tex_repeats / height;
    if (!wall->start_tex_at_top) {
        tex_y += tex_y_inc * height;
        tex_y_inc *= -1.f;
    }

    for (int32_t y = top; y <= bottom; ++y, tex_y += tex_y_inc) {
        if (y < 0) {
            // FIXME: compiler can probably do this
            tex_y += tex_y_inc * -y;
            y = 0;
        } else if (y >= R_scr_height) {
            break;
        }

        float tiled_tex_y = fmodf(tex_y, 1.f);
        if (!wall->start_tex_at_top)
            tiled_tex_y = fmodf(1.f - tiled_tex_y, 1.f);

        struct Vec2i phys_tex_p =
            Tx_norm_to_phys(tex, Vec2(tex_x, tiled_tex_y));
        assert(phys_tex_p.y >= 0 && phys_tex_p.y < tex->height);
        isize_t txl_idx = Idx_2d_to_1d(phys_tex_p, tex->width);

        isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
        assert(idx < R_n_pixels() && idx >= 0);
        if (frame->px_depths[idx] != FLT_MAX)
            continue;
        frame->px_depths[idx] = depth;
        frame->pixels[idx] = R_cur_palette[R_apply_lighting(
            tex->texels[txl_idx], depth, wall->parent)];
        wall->parent->visible = true;
    }
}

static void render_portal_column(int32_t x, int32_t bottom, int32_t top,
                                 float bottom_cam, float top_cam, float tex_x,
                                 const struct Tx_Tex *tex,
                                 const struct M_Wall *wall,
                                 struct R_Frame *frame, const struct R_BSP *bsp,
                                 const struct P_Player *cam, float depth)
{
    if (bottom == top)
        return;

    // OPTIM: cache this?
    const struct M_Sector *dest = M_portal_dest(wall, bsp);
    if (!dest)
        Err_crash("portal leading to nowhere\n");

    float dest_bottom_cam = dest->bottom - cam->pos.z;
    float dest_top_cam = dest->top - cam->pos.z;

    // int to float casts! avert your eyes!
    int32_t dest_bottom = Math_mix(
        top, bottom, Math_norm_dist(top_cam, bottom_cam, dest_bottom_cam));
    int32_t dest_top = Math_mix(
        top, bottom, Math_norm_dist(top_cam, bottom_cam, dest_top_cam));

    if (dest_top > top)
        render_column(x, dest_top, top, dest_top_cam, top_cam, tex_x, tex, wall,
                      frame, depth);
    if (dest_bottom < bottom)
        render_column(x, bottom, dest_bottom, dest_bottom_cam, bottom_cam,
                      tex_x, tex, wall, frame, depth);
}

struct M_Wall M_Wall(struct Vec2 start, struct Vec2 end, isize_t tex,
                     struct Vec2 tex_offset, struct Vec2 tex_scale,
                     bool is_portal, struct M_Sector *parent)
{
    struct M_Wall ret;
    ret.start = start;
    ret.end = end;
    ret.tex = tex;
    ret.tex_offset = tex_offset;
    ret.tex_scale = tex_scale;
    ret.start_tex_at_top = false;
    ret.is_portal = is_portal;
    ret.parent = parent;
    return ret;
}

static void render_ceiling(const struct M_Wall *wall, const struct Tx_Tex *tex,
                           int32_t start_top, int32_t end_top, int32_t start_x,
                           int32_t end_x, const struct P_Player *camera,
                           struct R_Frame *frame)
{
    if (start_top < 0 && end_top < 0)
        return;

    struct R_Visplane ceiling = R_Visplane(0, MATH_MAX(start_top, end_top));
    struct Math_Plane cam_p = Math_player_plane(camera);
    float x_slope = start_top == end_top
                        ? 0.f
                        : (float)(end_x - start_x) / (end_top - start_top);

    float flat_height = wall->parent->top;
    if (tex->is_sky)
        flat_height += R_SKY_HEIGHT_BOOST;

    for (int32_t y = 0; y < ceiling.height; ++y) {
        struct R_VisplSpan *span = &ceiling.spans[y];

        if (y < start_top)
            span->start_x = start_x;
        else
            span->start_x = start_x + (y - start_top) * x_slope;
        span->start_wrld = Vec3_to_Vec2(flat_coords_to_world_coords(
            flat_height, camera, Vec2i(span->start_x, y)));

        if (y < end_top)
            span->end_x = end_x;
        else
            span->end_x = end_x + (y - end_top) * x_slope;
        span->end_wrld = Vec3_to_Vec2(flat_coords_to_world_coords(
            flat_height, camera, Vec2i(span->end_x, y)));

        span->depth = Math_perp_dist(&cam_p, span->start_wrld);
    }

    R_render_visplane(&ceiling, tex, frame, wall->parent);
    R_Visplane_deinit(&ceiling);
}

static void render_floor(const struct M_Wall *wall, const struct Tx_Tex *tex,
                         int32_t start_bottom, int32_t end_bottom,
                         int32_t start_x, int32_t end_x,
                         const struct P_Player *camera, struct R_Frame *frame)
{
    if (start_bottom >= R_scr_height && end_bottom >= R_scr_height)
        return;

    struct R_Visplane floor =
        R_Visplane(MATH_MIN(start_bottom, end_bottom), R_scr_height - 1);
    float flat_height = wall->parent->bottom;
    struct Math_Plane cam_p = Math_player_plane(camera);
    float x_slope =
        start_bottom == end_bottom
            ? 0.f
            : (float)(end_x - start_x) / (end_bottom - start_bottom);

    for (int32_t y = floor.start_y; y < R_scr_height; ++y) {
        struct R_VisplSpan *span = &floor.spans[y - floor.start_y];

        if (y >= start_bottom)
            span->start_x = start_x;
        else
            span->start_x = start_x + (y - start_bottom) * x_slope;
        span->start_wrld = Vec3_to_Vec2(flat_coords_to_world_coords(
            flat_height, camera, Vec2i(span->start_x, y)));

        if (y >= end_bottom)
            span->end_x = end_x;
        else
            span->end_x = end_x + (y - end_bottom) * x_slope;
        span->end_wrld = Vec3_to_Vec2(flat_coords_to_world_coords(
            flat_height, camera, Vec2i(span->end_x, y)));

        span->depth = Math_perp_dist(&cam_p, span->start_wrld);
    }

    R_render_visplane(&floor, tex, frame, wall->parent);
    R_Visplane_deinit(&floor);
}

// TODO: divide this into smaller functions this function is hella long
void M_render_wall(const struct M_Wall *wall, const struct P_Player *player,
                   struct R_Frame *frame, const struct Tx_Tex *texs,
                   const struct R_BSP *bsp)
{
    struct Vec2 ppos_2d = Vec3_to_Vec2(player->pos);

    float start_tex_x = 0.f;

    // world space -> cam space
    struct Vec2 start_cam =
        Vec2_rotate(Vec2_sub(wall->start, ppos_2d), player->yaw);
    struct Vec2 end_cam =
        Vec2_rotate(Vec2_sub(wall->end, ppos_2d), player->yaw);
    float bottom_cam = wall->parent->bottom - player->pos.z;
    float top_cam = wall->parent->top - player->pos.z;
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

    if (end_x < 0 || start_x >= R_scr_width)
        return;

    // NOTE: THE FLOOR AND CEILING MUST BE RENDERED BEFORE THE WALL ITSELF
    //       OR THINGS SOMETIMES BREAK!
    render_ceiling(wall, &texs[wall->parent->ceil_tex], start_top, end_top,
                   start_x, end_x, player, frame);
    render_floor(wall, &texs[wall->parent->floor_tex], start_bottom, end_bottom,
                 start_x, end_x, player, frame);

    for (int32_t x = start_x; x <= end_x; ++x) {
        if (x < 0)
            x = 0;
        else if (x >= R_scr_width)
            break;

        float t = (float)(x - start_x) / MATH_MAX(end_x - start_x, 1);
        float depth = 1.f / Math_mix(1.f / start_cam.y, 1.f / end_cam.y, t);

        if (frame->clmn_depths[x] <= depth)
            continue;
        if (!wall->is_portal)
            frame->clmn_depths[x] = depth;

        int32_t col_bottom = Math_mix(start_bottom, end_bottom, t);
        int32_t col_top = Math_mix(start_top, end_top, t);
        float tex_x = fmodf(
            (Math_mix(start_tex_x / start_cam.y, end_tex_x / end_cam.y, t) *
                 depth +
             wall->tex_offset.x) /
                wall->tex_scale.x,
            1.f);

        if (wall->is_portal)
            render_portal_column(x, col_bottom, col_top, bottom_cam, top_cam,
                                 tex_x, &texs[wall->tex], wall, frame, bsp,
                                 player, depth);
        else
            render_column(x, col_bottom, col_top, bottom_cam, top_cam, tex_x,
                          &texs[wall->tex], wall, frame, depth);
    }
}

struct Vec2 M_wall_center(const struct M_Wall *self)
{
    return Vec2_mix(self->start, self->end, 0.5f);
}

struct M_Sector *M_portal_dest(const struct M_Wall *self,
                               const struct R_BSP *bsp)
{
    struct Vec2 c = M_wall_center(self);
    struct Math_Plane plane = Math_wall_plane(self);
    struct Vec2 p = Vec2_sub(c, Vec2_mul(plane.normal, PORTAL_WIDTH_EPSILON));
    struct M_Sector *ret = R_get_point_sector(bsp, p);
    if (!ret)
        Err_crash("portal leading to nowhere\n");
    return ret;
}

DEFINE_VECTORIMPL_FUNCS(M_WallVec, struct M_Wall)
DEFINE_VECTORIMPL_FUNCS(M_WallCPtrVec, const struct M_Wall *)
