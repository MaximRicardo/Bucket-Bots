#include "r_bsp.h"
#include "err_funcs.h"
#include "isize.h"
#include "m_wall.h"
#include "math_aabb.h"
#include "math_funcs.h"
#include "math_line.h"
#include "math_plane.h"
#include "p_player.h"
#include "vec2.h"
#include "vec3.h"
#include <assert.h>
#include <float.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SPLIT_PLANE_EPSILON 0.01f
#define COINCIDENT_EPSILON 0.01f
#define MIN_WALL_LEN 0.01f
#define RAY_LENGTH 10000.f
#define OPTIMIZE_BSP true

static bool wall_too_small(const struct M_Wall *wall)
{
    return Vec2_dist(wall->end, wall->start) < MIN_WALL_LEN;
}

static struct R_BSPNode *alloc_and_init_node(const struct M_Wall *wall)
{
    struct R_BSPNode *ret = malloc(sizeof(*ret));
    *ret = R_BSPNode(wall);
    return ret;
}

struct R_BSPNode R_BSPNode(const struct M_Wall *wall)
{
    struct R_BSPNode ret;
    ret.plane = Math_wall_plane(wall);
    ret.walls = M_WallVec();
    M_WallVec_push_back(&ret.walls, *wall);
    ret.behind = NULL;
    ret.infront = NULL;

    return ret;
}

void R_BSPNode_deinit(struct R_BSPNode *self)
{
    if (self->behind) {
        R_BSPNode_deinit(self->behind);
        free(self->behind);
    }
    if (self->infront) {
        R_BSPNode_deinit(self->infront);
        free(self->infront);
    }

    M_WallVec_deinit(&self->walls, NULL);
}

void R_insert_wall(struct R_BSPNode *self, const struct M_Wall *wall)
{
    if (wall_too_small(wall))
        return;

    struct Math_Plane wall_p = Math_wall_plane(wall);
    if (Math_planes_coincident(&self->plane, &wall_p, COINCIDENT_EPSILON)) {
        M_WallVec_push_back(&self->walls, *wall);
        return;
    }

    struct M_Wall infront, behind;
    enum Math_SplitRet split =
        Math_split_wall(wall, &self->plane, &infront, &behind);

    if ((split == MATH_SPLIT_BEHIND || split == MATH_SPLIT_BOTH) &&
        !wall_too_small(&behind)) {
        assert(Math_point_behind(&self->plane, M_wall_center(&behind)));

        if (self->behind)
            R_insert_wall(self->behind, &behind);
        else
            self->behind = alloc_and_init_node(&behind);
    }
    if ((split == MATH_SPLIT_INFRONT || split == MATH_SPLIT_BOTH) &&
        !wall_too_small(&infront)) {
        assert(Math_point_infront(&self->plane, M_wall_center(&infront)));

        if (self->infront)
            R_insert_wall(self->infront, &infront);
        else
            self->infront = alloc_and_init_node(&infront);
    }
}

static void render_node_walls(const struct R_BSPNode *self,
                              const struct P_Player *player,
                              struct R_Frame *frame,
                              const struct Tx_TexVec *texs,
                              const struct R_BSP *tree)
{
    for (isize_t i = 0; i < self->walls.size; ++i) {
        M_render_wall(&self->walls.elems[i], player, frame, texs->elems, tree);
    }
}

void R_render_bsp_node(const struct R_BSPNode *self,
                       const struct P_Player *player, struct R_Frame *frame,
                       const struct Tx_TexVec *texs, const struct R_BSP *tree)
{
    bool player_behind =
        Math_point_behind(&self->plane, Vec3_to_Vec2(player->pos));

    // front to back traversal
    const struct R_BSPNode *first =
        player_behind ? self->behind : self->infront;
    const struct R_BSPNode *last = player_behind ? self->infront : self->behind;

    if (first)
        R_render_bsp_node(first, player, frame, texs, tree);
    render_node_walls(self, player, frame, texs, tree);
    if (last)
        R_render_bsp_node(last, player, frame, texs, tree);
}

static isize_t n_intersected_walls(const struct M_Wall *wall,
                                   const struct M_SectorVec *sects)
{
    isize_t n = 0;

    struct Math_Plane wall_p = Math_wall_plane(wall);

    for (isize_t i = 0; i < sects->size; ++i) {
        const struct M_Sector *sect = &sects->elems[i];
        for (isize_t j = 0; j < sect->walls.size; ++j) {
            const struct M_Wall *other = &sect->walls.elems[j];

            // walls with either point on the plane are considered to only
            // be on one side.
            bool start_on =
                Math_point_on(&wall_p, other->start, SPLIT_PLANE_EPSILON);
            bool end_on =
                Math_point_on(&wall_p, other->end, SPLIT_PLANE_EPSILON);
            if (start_on || end_on)
                continue;

            bool start_infront = Math_point_infront(&wall_p, other->start);
            bool end_infront = Math_point_infront(&wall_p, other->end);
            if (start_infront != end_infront)
                ++n;
        }
    }

    return n;
}

/*
static bool wall_in_vec(const struct M_Wall *wall,
                        const struct M_WallCPtrVec *vec)
{
    for (isize_t i = 0; i < vec->size; ++i) {
        if (wall == vec->elems[i])
            return true;
    }

    return false;
}
*/

static const struct M_SectorVec *compare_walls_sects = NULL;

// WARN: NOT THREAD SAFE BECAUSE THE C STDLIB IS DUMB!
// NOTE: SET COMPARE_WALLS_SECTS BEFORE CALLING!
static int compare_walls(const void *a_v, const void *b_v)
{
    struct M_Wall *const *a = a_v;
    struct M_Wall *const *b = b_v;

    isize_t a_inters = n_intersected_walls(*a, compare_walls_sects);
    isize_t b_inters = n_intersected_walls(*b, compare_walls_sects);
    // sorted from least to most intersections
    return b_inters - a_inters;
}

static struct M_WallCPtrVec sort_walls(const struct M_SectorVec *sects)
{
    struct M_WallCPtrVec sorted = M_WallCPtrVec();
    for (isize_t i = 0; i < sects->size; ++i) {
        const struct M_Sector *sect = &sects->elems[i];
        for (isize_t j = 0; j < sect->walls.size; ++j)
            M_WallCPtrVec_push_back(&sorted, &sect->walls.elems[j]);
    }

    compare_walls_sects = sects;
    qsort(sorted.elems, sorted.size, sizeof(*sorted.elems), compare_walls);

    /*
    for (isize_t i = 0; i < sects->size; ++i) {
        const struct M_Sector *sect = &sects->elems[i];

        const struct M_Wall *best = NULL;
        int64_t best_score = INT64_MIN;

        for (isize_t j = 0; j < sect->walls.size; ++j) {
            const struct M_Wall *wall = &sect->walls.elems[j];
            if (wall_in_vec(wall, &sorted))
                continue;

            isize_t intersections = n_intersected_walls(wall, sects);
            // doesn't get any better than 0 intersections
            if (intersections == 0) {
                best = wall;
                break;
            }

            int64_t score = -intersections;

            if (score > best_score) {
                best = wall;
            }
        }

        assert(best);
        M_WallCPtrVec_push_back(&sorted, best);
    }
    */

    return sorted;
}

struct R_BSP R_BSP(struct M_SectorVec *sects) {
    assert(sects->size > 0);
    assert(sects->elems[0].walls.size > 0);

    struct R_BSP ret;
    ret.root = alloc_and_init_node(&sects->elems[0].walls.elems[0]);

    if (OPTIMIZE_BSP) {
        struct M_WallCPtrVec sorted = sort_walls(sects);
        for (isize_t i = 0; i < sorted.size; ++i)
            R_insert_wall(ret.root, sorted.elems[i]);
        M_WallCPtrVec_deinit(&sorted, NULL);
    } else {
        for (isize_t i = 0; i < sects->size; ++i) {
            const struct M_Sector *sect = &sects->elems[i];
            for (isize_t j = 0; j < sect->walls.size; ++j) {
                R_insert_wall(ret.root, &sect->walls.elems[j]);
            }
        }
    }

    return ret;
}

void R_BSP_deinit(struct R_BSP *self)
{
    assert(self->root);

    R_BSPNode_deinit(self->root);
    free(self->root);
}

void R_render_bsp(const struct R_BSP *self, const struct P_Player *player,
                  struct R_Frame *frame, const struct Tx_TexVec *texs)
{
    assert(self->root);

    R_render_bsp_node(self->root, player, frame, texs, self);
}

static isize_t highest_node_depth(const struct R_BSPNode *self,
                                  isize_t cur_depth)
{
    isize_t ret = cur_depth;
    if (self->behind)
        ret = MATH_MAX(ret, highest_node_depth(self->behind, cur_depth + 1));
    if (self->infront)
        ret = MATH_MAX(ret, highest_node_depth(self->infront, cur_depth + 1));
    return ret;
}

isize_t R_highest_depth(const struct R_BSP *self)
{
    assert(self->root);

    return highest_node_depth(self->root, 0);
}

static struct M_Wall *first_visible_wall(const struct M_WallVec *walls,
                                         struct Vec2 p)
{
    for (isize_t i = 0; i < walls->size; ++i) {
        struct Math_Plane wall_p = Math_wall_plane(&walls->elems[i]);
        if (Math_point_infront(&wall_p, p))
            return &walls->elems[i];
    }

    return NULL;
}

static struct M_Sector *get_point_sector(const struct R_BSPNode *node,
                                         struct Vec2 p)
{
    bool p_behind = Math_point_behind(&node->plane, p);

    const struct R_BSPNode *next = p_behind ? node->behind : node->infront;

    const struct M_Wall *first_vis = first_visible_wall(&node->walls, p);

    if (next)
        return get_point_sector(next, p);
    else if (first_vis)
        return first_vis->parent;
    else
        return NULL;
}

struct M_Sector *R_get_point_sector(const struct R_BSP *bsp, struct Vec2 p)
{
    assert(bsp->root);
    return get_point_sector(bsp->root, p);
}

static bool skip_portal_coll(const struct M_Wall *portal, float line_bottom,
                             float line_top, const struct R_BSP *bsp)
{
    struct M_Sector *dest = M_portal_dest(portal, bsp);
    if (!dest)
        Err_crash("portal leading to nowhere\n");

    if (line_bottom < dest->bottom)
        return false;
    else if (line_top > dest->top)
        return false;
    return true;
}

static bool node_line_intersection(const struct R_BSPNode *node,
                                   const struct Math_Line *line,
                                   float line_bottom, float line_top,
                                   bool ignore_portals, struct Vec2 *hit_p,
                                   struct M_Wall *hit_wall,
                                   const struct R_BSP *bsp, float wall_offset)
{
    for (isize_t i = 0; i < node->walls.size; ++i) {
        struct M_Wall *wall = &node->walls.elems[i];

        struct Math_Plane wall_plane = Math_wall_plane(wall);
        if (Math_point_behind(&wall_plane, line->start))
            continue;
        if (ignore_portals && wall->is_portal &&
            skip_portal_coll(wall, line_bottom, line_top, bsp))
            continue;

        struct Vec2 wall_dir = Vec2_normalize(Vec2_sub(wall->end, wall->start));
        struct Math_Line wall_l = Math_Line(wall->start, wall->end);

        wall_l.start =
            Vec2_add(wall_l.start, Vec2_mul(wall_plane.normal, wall_offset));
        wall_l.start = Vec2_add(wall_l.start, Vec2_mul(wall_dir, -wall_offset));

        wall_l.end =
            Vec2_add(wall_l.end, Vec2_mul(wall_plane.normal, wall_offset));
        wall_l.end = Vec2_add(wall_l.end, Vec2_mul(wall_dir, wall_offset));

        if (Math_lines_intersection(&wall_l, line, hit_p)) {
            *hit_wall = *wall;
            return true;
        }
    }

    return false;
}

static bool line_intersection(const struct R_BSPNode *node,
                              const struct Math_Line *line, float bottom,
                              float top, bool ignore_portals,
                              struct Vec2 *hit_p, struct M_Wall *hit_wall,
                              const struct R_BSP *tree, float wall_offset)
{
    bool start_behind = Math_point_behind(&node->plane, line->start);

    // front to back traversal
    const struct R_BSPNode *first = start_behind ? node->behind : node->infront;
    const struct R_BSPNode *last = start_behind ? node->infront : node->behind;

    if (first && line_intersection(first, line, bottom, top, ignore_portals,
                                   hit_p, hit_wall, tree, wall_offset))
        return true;

    if (node_line_intersection(node, line, bottom, top, ignore_portals, hit_p,
                               hit_wall, tree, wall_offset))
        return true;

    if (last && line_intersection(last, line, bottom, top, ignore_portals,
                                  hit_p, hit_wall, tree, wall_offset))
        return true;

    return false;
}

bool R_ray2d_bsp_intersection(const struct Math_Ray2D *ray, float bottom,
                              float top, const struct R_BSP *bsp,
                              bool ignore_portals, struct Vec2 *hit_p,
                              struct M_Wall *hit_wall)
{
    assert(bsp->root);

    struct Math_Line line = Math_Line(
        ray->origin, Vec2_add(ray->origin, Vec2_mul(ray->dir, RAY_LENGTH)));

    return R_line_bsp_intersection(&line, bottom, top, bsp, ignore_portals,
                                   hit_p, hit_wall);
}

bool R_line_bsp_intersection(const struct Math_Line *line, float bottom,
                             float top, const struct R_BSP *bsp,
                             bool ignore_portals, struct Vec2 *hit_p,
                             struct M_Wall *hit_wall)
{
    assert(bsp->root);
    return line_intersection(bsp->root, line, bottom, top, ignore_portals,
                             hit_p, hit_wall, bsp, 0.f);
}

#if 0
// adds extra vertices to the box for the middle of each line
static void aabb2d_extra_verts(const struct Math_AABB2D *box, struct Vec2 vs[8])
{
    Math_aabb2d_vertices(box, vs);

    vs[4] = Vec2_mix(vs[0], vs[1], 0.5f);
    vs[5] = Vec2_mix(vs[1], vs[2], 0.5f);
    vs[6] = Vec2_mix(vs[2], vs[3], 0.5f);
    vs[7] = Vec2_mix(vs[3], vs[0], 0.5f);
}

static bool closest_aabb2d_line_intersection(
    const struct Math_AABB2D *box, struct Vec2 move_dist, float bottom,
    float top, const struct R_BSP *bsp, bool ignore_portals, struct Vec2 *hit_p,
    isize_t *hit_v, struct M_Wall *hit_wall)
{
    struct Vec2 vs[8];
    aabb2d_extra_verts(box, vs);
    struct Vec2 center = Math_aabb2d_center(box);

    float closest_dist = FLT_MAX;
    bool hit = false;

    for (isize_t i = 0; i < S_ARR_LEN(vs); ++i) {
        struct Math_Line line = Math_Line(vs[i], Vec2_add(vs[i], move_dist));
        struct Vec2 l_hit_p;
        struct M_Wall l_hit_wall;
        if (!R_line_bsp_intersection(&line, bottom, top, bsp, ignore_portals,
                                     &l_hit_p, &l_hit_wall))
            continue;

        float dist = Vec2_dist(l_hit_p, center);
        if (dist < closest_dist) {
            hit = true;
            closest_dist = dist;
            *hit_p = l_hit_p;
            *hit_v = i;
            *hit_wall = l_hit_wall;
        }
    }

    return hit;
}
#endif

// FIXME: this is absolute garbage but it mostly works so i'll just hope no one
//        stumbles into the million bugs this function has.
bool R_moving_aabb2d_bsp_intersection(const struct Math_AABB2D *box,
                                      struct Vec2 move_dist, float bottom,
                                      float top, const struct R_BSP *bsp,
                                      bool ignore_portals,
                                      struct Vec2 *hit_center,
                                      struct M_Wall *hit_wall)
{
    /*
    struct Vec2 vs[8];
    aabb2d_extra_verts(box, vs);
    struct Vec2 center = Math_aabb2d_center(box);

    struct Vec2 closest_hit;
    isize_t closest_v;
    if (!closest_aabb2d_line_intersection(box, move_dist, bottom, top, bsp,
                                          ignore_portals, &closest_hit,
                                          &closest_v, hit_wall))
        return false;

    *hit_center = Vec2_add(center, Vec2_sub(closest_hit, vs[closest_v]));
    return true;
    */

    assert(bsp->root);

    struct Vec2 c = Math_aabb2d_center(box);
    struct Math_Line line = Math_Line(c, Vec2_add(c, move_dist));

    struct Vec2 dims = Math_aabb2d_dims(box);
    // a cylinder approximating the box
    float radius = MATH_MAX(dims.x, dims.y);

    return line_intersection(bsp->root, &line, bottom, top, ignore_portals,
                             hit_center, hit_wall, bsp, radius);
}
