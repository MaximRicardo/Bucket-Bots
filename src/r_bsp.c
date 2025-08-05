#include "r_bsp.h"
#include "err_funcs.h"
#include "isize.h"
#include "m_wall.h"
#include "math_funcs.h"
#include "math_line.h"
#include "math_plane.h"
#include "p_player.h"
#include "vec2.h"
#include "vec3.h"
#include <assert.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SPLIT_PLANE_EPSILON 0.01f
#define COINCIDENT_EPSILON 0.01f
#define MIN_WALL_LEN 0.01f
#define RAY_LENGTH 10000.f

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

struct R_BSP R_BSP(struct M_SectorVec *sects) {
    assert(sects->size > 0);
    assert(sects->elems[0].walls.size > 0);

    struct R_BSP ret;
    ret.root = alloc_and_init_node(&sects->elems[0].walls.elems[0]);

    for (isize_t i = 0; i < sects->size; ++i) {
        const struct M_Sector *sect = &sects->elems[i];
        for (isize_t j = 0; j < sect->walls.size; ++j) {
            R_insert_wall(ret.root, &sect->walls.elems[j]);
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

static bool skip_portal_coll(const struct M_Wall *portal, float height,
                             struct Vec3 hitbox_size, const struct R_BSP *bsp)
{
    struct M_Sector *dest = M_portal_dest(portal, bsp);
    if (!dest)
        Err_crash("portal leading to nowhere\n");

    if (height - hitbox_size.y < dest->bottom)
        return false;
    else if (height + hitbox_size.y > dest->top)
        return false;
    return true;
}

// FIXME: very half-assed implementation!
static bool node_line_intersection(const struct R_BSPNode *node,
                                   const struct Math_Line *line, float height,
                                   bool ignore_portals, struct Vec2 *hit_p,
                                   struct M_Wall *hit_wall,
                                   struct Vec3 hitbox_size,
                                   const struct R_BSP *bsp)
{
    float wall_movdist = Math_mix(hitbox_size.x, hitbox_size.y, 0.5f);

    for (isize_t i = 0; i < node->walls.size; ++i) {
        struct M_Wall *wall = &node->walls.elems[i];
        struct Math_Plane wall_plane = Math_wall_plane(wall);

        if (Math_point_behind(&wall_plane, line->start))
            continue;
        if (ignore_portals && wall->is_portal &&
            skip_portal_coll(wall, height, hitbox_size, bsp))
            continue;

        struct Vec2 wall_forward = wall_plane.normal;
        struct Vec2 wall_right =
            Vec2_normalize(Vec2_sub(wall->start, wall->end));

        struct Math_Line wall_l = Math_Line(wall->start, wall->end);

        wall_l.start =
            Vec2_add(wall_l.start, Vec2_mul(wall_forward, wall_movdist));
        wall_l.end = Vec2_add(wall_l.end, Vec2_mul(wall_forward, wall_movdist));

        wall_l.start =
            Vec2_add(wall_l.start, Vec2_mul(wall_right, wall_movdist));
        wall_l.end = Vec2_add(wall_l.end, Vec2_mul(wall_right, -wall_movdist));

        if (Math_lines_intersection(&wall_l, line, hit_p)) {
            *hit_wall = *wall;
            return true;
        }
    }

    return false;
}

static bool line_intersection(const struct R_BSPNode *node,
                              const struct Math_Line *line, float height,
                              bool ignore_portals, struct Vec2 *hit_p,
                              struct M_Wall *hit_wall, struct Vec3 hitbox_size,
                              const struct R_BSP *tree)
{
    bool start_behind = Math_point_behind(&node->plane, line->start);

    // front to back traversal
    const struct R_BSPNode *first = start_behind ? node->behind : node->infront;
    const struct R_BSPNode *last = start_behind ? node->infront : node->behind;

    if (first && line_intersection(first, line, height, ignore_portals, hit_p,
                                   hit_wall, hitbox_size, tree))
        return true;

    if (node_line_intersection(node, line, height, ignore_portals, hit_p,
                               hit_wall, hitbox_size, tree))
        return true;

    if (last && line_intersection(last, line, height, ignore_portals, hit_p,
                                  hit_wall, hitbox_size, tree))
        return true;

    return false;
}

bool R_ray2d_intersection(const struct Math_Ray2D *ray, float height,
                          const struct R_BSP *bsp, bool ignore_portals,
                          struct Vec2 *hit_p, struct M_Wall *hit_wall,
                          struct Vec3 hitbox_size)
{
    assert(bsp->root);

    struct Math_Line line = Math_Line(
        ray->origin, Vec2_add(ray->origin, Vec2_mul(ray->dir, RAY_LENGTH)));

    return R_line_intersection(&line, height, bsp, ignore_portals, hit_p,
                               hit_wall, hitbox_size);
}

bool R_line_intersection(const struct Math_Line *line, float height,
                         const struct R_BSP *bsp, bool ignore_portals,
                         struct Vec2 *hit_p, struct M_Wall *hit_wall,
                         struct Vec3 hitbox_size)
{
    assert(bsp->root);
    return line_intersection(bsp->root, line, height, ignore_portals, hit_p,
                             hit_wall, hitbox_size, bsp);
}
