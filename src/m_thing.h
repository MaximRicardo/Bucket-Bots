#pragma once

#include "isize.h"
#include "math_aabb.h"
#include "r_bsp.h"
#include "r_frame.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec3.h"
#include "vector.h"

struct P_Player;

struct M_Thing;
struct M_ThingVec;

enum M_ThingType {

    M_BUCKET_THING, // This, is a bucket.
                    // Dear God..
    M_KNIGHT_THING,
    M_SHOTGUN_THING,
    M_LEVEL_END,
    M_ENEMY_FIREBALL_THING,
    M_BLOOD_PARTICLE_THING, // generated when you shoot an enemy
    M_WALL_PARTICLE_THING,  // generated when you shoot a wall

};

struct M_ThingAttribs {

    struct Vec2 size;
    isize_t base_tex;
    isize_t next_base_tex;
    float update_tex_cd;
    bool has_gravity;
    bool has_collision;
    // returns false if the item can't be picked up
    bool (*pickup)(struct M_Thing *self, struct P_Player *player);
    void (*move)(struct M_Thing *self, struct P_Player *player,
                 struct M_ThingVec *things, const struct R_BSP *bsp,
                 float delta_time);
    float switch_dir_cd;
    struct Vec2 dir;
    float health;
    bool erase_on_death;
    bool erase_on_death_sec_anim;
    float attack_cd;
    void (*attack)(struct M_Thing *self, struct P_Player *player,
                   struct M_ThingVec *things, const struct R_BSP *bsp);
    struct M_Thing *parent;
};

struct M_ThingAttribs M_ThingAttribs(enum M_ThingType type);

struct M_Thing {

    struct Vec3 pos; // the middle of the thing
    float yaw;

    bool disabled;
    bool dead; // if this is true, disabled is also true but not necessarily
               // vice versa.
    bool aggrod;

    enum M_ThingType type;

    // type dependent attributes:
    // not memory efficient but luckly this game isn't gonna be played on
    // systems with like 2 bytes of ram.
    struct M_ThingAttribs attribs;
};

struct M_Thing M_Thing(struct Vec3 pos, enum M_ThingType type);

// the texture to be used for each thing is dependent on the direction it is
// facing relative to the player
isize_t M_cur_thing_tex(const struct M_Thing *self,
                        const struct P_Player *player);
void M_render_thing(const struct M_Thing *self, const struct P_Player *player,
                    struct R_Frame *frame, const struct Tx_Tex *texs,
                    const struct R_BSP *bsp);
void M_update_thing(struct M_Thing *self, struct P_Player *player,
                    struct M_ThingVec *things, const struct R_BSP *bsp,
                    float delta_time);
struct Math_AABB2D M_thing_aabb2d(const struct M_Thing *self);

VECTORIMPL_CREATE_STRUCT(M_ThingVec, struct M_Thing);
DECLARE_VECTORIMPL_FUNCS(M_ThingVec, struct M_Thing)

void M_update_things(struct M_ThingVec *things, struct P_Player *player,
                     const struct R_BSP *bsp, float delta_time);
struct M_Thing *M_closest_thing_hit(const struct M_ThingVec *things,
                                    const struct Math_Line *line,
                                    struct Vec2 *hit_p);
