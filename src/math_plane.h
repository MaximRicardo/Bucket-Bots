#pragma once

#include "math_line.h"
#include "vec2.h"
#include <stdbool.h>

struct M_Wall;
struct P_Player;

enum Math_SplitRet {

    MATH_SPLIT_INFRONT,
    MATH_SPLIT_BEHIND,
    MATH_SPLIT_BOTH,

};

struct Math_Plane {

    struct Vec2 normal;
    float d;
};

struct Math_Plane Math_Plane(struct Vec2 normal, float d);
// the normal points in the direction in which the wall is visible after
// backface culling. a point in the direction of the normal will see the start
// point of the wall as the wall's left edge
struct Math_Plane Math_wall_plane(const struct M_Wall *wall);
struct Math_Plane Math_line_plane(const struct Math_Line *line);
struct Math_Plane Math_player_plane(const struct P_Player *player);
// NOTE: ASSUMES THERE IS AN INTERSECTION
struct Vec2 Math_line_plane_intersection(const struct Math_Plane *self,
                                         struct Vec2 start, struct Vec2 end,
                                         float *t);
bool Math_line_intersects(const struct Math_Plane *self, struct Vec2 start,
                          struct Vec2 end);
bool Math_point_behind(const struct Math_Plane *self, struct Vec2 p);
bool Math_point_infront(const struct Math_Plane *self, struct Vec2 p);
bool Math_point_on(const struct Math_Plane *self, struct Vec2 p, float epsilon);
enum Math_SplitRet Math_split_wall(const struct M_Wall *self,
                                   const struct Math_Plane *plane,
                                   struct M_Wall *infront,
                                   struct M_Wall *behind);
bool Math_planes_coincident(const struct Math_Plane *a,
                            const struct Math_Plane *b, float epsilon);
struct Math_Plane Math_flip_plane(const struct Math_Plane *self);
float Math_perp_dist(const struct Math_Plane *self, struct Vec2 p);
float Math_signed_perp_dist(const struct Math_Plane *self, struct Vec2 p);
