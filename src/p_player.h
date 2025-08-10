#pragma once

#include "m_mover.h"
#include "m_thing.h"
#include "p_guns.h"
#include "r_bsp.h"
#include "vec3.h"
#include <stdint.h>

#define P_PLAYER_MASS 70
#define P_PLAYER_FRICTION_COEF 0.90625f
#define P_PLAYER_HEIGHT 1.77f
#define P_PLAYER_EYE_HEIGHT 1.63f
#define P_PLAYER_LEDGE_CLIMB_HEIGHT 1.f
#define P_HITBOX_SIZE Vec3(0.5f, 0.5f, P_PLAYER_HEIGHT)
// FIXME: seems a little slow rn so i just increased the value for now but fix
//        later
#define P_SMALL_G (9.81f * 3.f)
#define P_PLAYER_JMP_FORCE (P_PLAYER_MASS * 10.f)

struct M_ThingVec;

struct P_Player {

    struct Vec3 pos;
    struct Vec3 vel;
    float yaw;

    float hfov;
    float vfov;

    float move_force;
    float strafe_force;
    float turn_speed;

    // only applies to the current frame
    bool moved;
    bool picked_up_shotgun;

    int32_t health;
    int32_t max_health;
    int32_t armor;
    int32_t max_armor;

    enum P_GunType gun;
    float shoot_cd;

    bool has_shotgun;

    bool reached_end;
};

struct P_Player P_Player(struct Vec3 pos, float yaw, float hfov,
                         float move_force, float strafe_force,
                         float turn_speed);

void P_apply_force(struct P_Player *self, struct Vec3 force);
void P_update(struct P_Player *self, float delta_time, const struct R_BSP *bsp,
              struct M_ThingVec *things, struct M_MoverVec *movers);
bool P_grounded(struct P_Player *self, const struct R_BSP *bsp);
struct Vec2 P_forward_vec(const struct P_Player *self);
struct Vec2 P_right_vec(const struct P_Player *self);
void P_interact(struct P_Player *self, const struct R_BSP *bsp,
                struct M_MoverVec *movers);
float P_bottom(const struct P_Player *self);
float P_top(const struct P_Player *self);
void P_shoot(struct P_Player *self, const struct R_BSP *bsp,
             struct M_ThingVec *things);
void P_take_dmg(struct P_Player *self, int32_t amount);
