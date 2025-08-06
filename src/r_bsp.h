#pragma once

#include "isize.h"
#include "m_sector.h"
#include "math_aabb.h"
#include "math_line.h"
#include "math_plane.h"
#include "math_ray.h"
#include "p_player.h"
#include "r_frame.h"
#include "tx_tex.h"

struct R_BSPNode {

    struct Math_Plane plane;
    struct M_WallVec walls; // coincident walls

    struct R_BSPNode *behind;
    struct R_BSPNode *infront;
};

struct R_BSPNode R_BSPNode(const struct M_Wall *wall);
void R_BSPNode_deinit(struct R_BSPNode *self);
void R_insert_wall(struct R_BSPNode *self, const struct M_Wall *wall);
void R_render_bsp_node(const struct R_BSPNode *self,
                       const struct P_Player *player, struct R_Frame *frame,
                       const struct Tx_TexVec *texs, const struct R_BSP *tree);

struct R_BSP {

    struct R_BSPNode *root;
};

struct R_BSP R_BSP(struct M_SectorVec *sects);
void R_BSP_deinit(struct R_BSP *self);
void R_render_bsp(const struct R_BSP *self, const struct P_Player *player,
                  struct R_Frame *frame, const struct Tx_TexVec *texs);
isize_t R_highest_depth(const struct R_BSP *self);
struct M_Sector *R_get_point_sector(const struct R_BSP *bsp, struct Vec2 p);
bool R_ray2d_bsp_intersection(const struct Math_Ray2D *ray, float bottom,
                              float top, const struct R_BSP *bsp,
                              bool ignore_portals, struct Vec2 *hit_p,
                              struct M_Wall *hit_wall);
bool R_line_bsp_intersection(const struct Math_Line *line, float bottom,
                             float top, const struct R_BSP *bsp,
                             bool ignore_portals, struct Vec2 *hit_p,
                             struct M_Wall *hit_wall);
bool R_moving_aabb2d_bsp_intersection(const struct Math_AABB2D *box,
                                      struct Vec2 move_dist, float bottom,
                                      float top, const struct R_BSP *bsp,
                                      bool ignore_portals,
                                      struct Vec2 *hit_center,
                                      struct M_Wall *hit_wall);
