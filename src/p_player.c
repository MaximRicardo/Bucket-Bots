#include "p_player.h"
#include "isize.h"
#include "m_mover.h"
#include "m_sector.h"
#include "m_thing.h"
#include "m_wall.h"
#include "math_aabb.h"
#include "math_fov.h"
#include "math_funcs.h"
#include "math_line.h"
#include "math_plane.h"
#include "p_guns.h"
#include "p_input.h"
#include "r_bsp.h"
#include "r_palette.h"
#include "random.h"
#include "vec2.h"
#include "vec3.h"
#include <stdint.h>
#include <string.h>

#define MOVED_EPSILON 0.1f
#define INTERACT_DIST 2.f
#define N_COLLISION_PASSES 3
#define COLL_MOV_BACK_DIST 0.02f
#define GROUNDED_EPSILON 0.01f
#define MAX_SHOOT_DIST 1000.f
#define SHOOT_PALETTE_TIME 0.1f

static float player_bottom_at_z(float z)
{
    return z - P_PLAYER_EYE_HEIGHT;
}

static float player_top_at_z(float z)
{
    return z + (P_PLAYER_HEIGHT - P_PLAYER_EYE_HEIGHT);
}

float P_bottom(const struct P_Player *self)
{
    return player_bottom_at_z(self->pos.z);
}

float P_top(const struct P_Player *self)
{
    return player_top_at_z(self->pos.z);
}

struct P_Player P_Player(struct Vec3 pos, float yaw, float hfov,
                         float move_force, float strafe_force, float turn_speed)
{
    struct P_Player ret;
    ret.pos = pos;
    ret.vel = Vec3(0.f, 0.f, 0.f);
    ret.yaw = yaw;
    ret.hfov = hfov;
    ret.vfov = Math_hfov_to_v(hfov);
    ret.move_force = move_force;
    ret.strafe_force = strafe_force;
    ret.turn_speed = turn_speed;
    ret.moved = false;
    ret.picked_up_shotgun = false;
    ret.health = 100;
    ret.max_health = 100;
    ret.armor = 0;
    ret.max_armor = 100;
    ret.gun = P_PISTOL;
    ret.shoot_cd = 0.f;
    ret.has_shotgun = false;
    ret.reached_end = false;
    return ret;
}

static struct Vec3 apply_map_collision(struct Vec3 old_pos, struct Vec3 new_pos,
                                       const struct R_BSP *bsp)
{
    struct Vec3 ret;

    struct Math_AABB2D old_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(old_pos), Vec3_to_Vec2(P_HITBOX_SIZE));
    struct Vec2 movdist_2d = Vec3_to_Vec2(Vec3_sub(new_pos, old_pos));

    float p_bottom =
        player_bottom_at_z(old_pos.z) + P_PLAYER_LEDGE_CLIMB_HEIGHT;
    float p_top = player_top_at_z(old_pos.z);

    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    if (R_moving_aabb2d_bsp_intersection(&old_box, movdist_2d, p_bottom, p_top,
                                         bsp, true, &hit_p, &hit_wall)) {
        struct Math_Plane plane = Math_wall_plane(&hit_wall);
        hit_p = Vec2_add(hit_p, Vec2_mul(plane.normal, COLL_MOV_BACK_DIST));
        ret = Vec3(hit_p.x, hit_p.y, new_pos.z);
    } else {
        ret = new_pos;
    }

    return ret;
}

static bool above_thing(struct Vec3 old_pos, struct Vec3 new_pos,
                        const struct M_Thing *thing)
{
    float player_bottom =
        MATH_MIN(player_bottom_at_z(old_pos.z), player_bottom_at_z(new_pos.z));
    float thing_top = thing->pos.z + thing->attribs.size.y / 2.f;
    return player_bottom > thing_top;
}

static bool below_thing(struct Vec3 old_pos, struct Vec3 new_pos,
                        const struct M_Thing *thing)
{
    float player_top =
        MATH_MAX(player_top_at_z(old_pos.z), player_top_at_z(new_pos.z));
    float thing_bottom = thing->pos.z - thing->attribs.size.y / 2.f;
    return player_top < thing_bottom;
}

static struct Vec3 apply_thing_collision(struct Vec3 old_pos,
                                         struct Vec3 new_pos,
                                         struct M_Thing *thing,
                                         struct P_Player *player)
{
    if (above_thing(old_pos, new_pos, thing) ||
        below_thing(old_pos, new_pos, thing))
        return new_pos;

    struct Math_AABB2D old_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(old_pos), Vec3_to_Vec2(P_HITBOX_SIZE));
    struct Vec2 movdist_2d = Vec3_to_Vec2(Vec3_sub(new_pos, old_pos));

    struct Math_AABB2D thing_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(thing->pos),
        Vec2(thing->attribs.size.x, thing->attribs.size.x));

    struct Vec2 hit_p;
    struct Math_Plane hit_plane;
    if (Math_aabb2d_collision(&old_box, movdist_2d, &thing_box, &hit_p,
                              &hit_plane)) {
        if (thing->attribs.pickup(thing, player) ||
            !thing->attribs.has_collision)
            return new_pos;
        hit_p = Vec2_add(hit_p, Vec2_mul(hit_plane.normal, COLL_MOV_BACK_DIST));
        return Vec3(hit_p.x, hit_p.y, new_pos.z);
    } else
        return new_pos;
}

static struct Vec3 apply_things_collision(struct Vec3 old_pos,
                                          struct Vec3 new_pos,
                                          struct M_ThingVec *things,
                                          struct P_Player *player)
{
    for (isize_t i = 0; i < things->size; ++i) {
        if (things->elems[i].disabled)
            continue;
        new_pos =
            apply_thing_collision(old_pos, new_pos, &things->elems[i], player);
    }

    return new_pos;
}

void P_apply_force(struct P_Player *self, struct Vec3 force)
{
    struct Vec3 accel = Vec3_div(force, P_PLAYER_MASS);
    self->vel = Vec3_add(self->vel, accel);
}

static void apply_gravity(struct P_Player *self, float delta_time)
{
    self->vel.z -= P_SMALL_G * delta_time;
}

static void apply_friction(struct P_Player *self)
{
    self->vel.x *= P_PLAYER_FRICTION_COEF;
    self->vel.y *= P_PLAYER_FRICTION_COEF;
    // height isn't affected by friction
}

static void limit_player_z(struct P_Player *self, const struct R_BSP *bsp)
{
    const struct M_Sector *sect =
        R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect) {
        // fixes an issue with falling through the floor when too close to a
        // wall
        self->vel.z = MATH_MAX(self->vel.z, 0.f);

        return;
    }

    float eye_bottom = sect->bottom + P_PLAYER_EYE_HEIGHT;
    float eye_top = sect->top - (P_PLAYER_HEIGHT - P_PLAYER_EYE_HEIGHT);

    if (self->pos.z < eye_bottom) {
        self->pos.z = eye_bottom;
        // remove any downwards velocity
        self->vel.z = MATH_MAX(self->vel.z, 0.f);
    } else if (self->pos.z > eye_top) {
        self->pos.z = eye_top;
        // remove any upwards velocity
        self->vel.z = MATH_MIN(self->vel.z, 0.f);
    }
}

static void update_pos(struct P_Player *self, float delta_time,
                       const struct R_BSP *bsp)
{
    self->pos = Vec3_add(self->pos, Vec3_mul(self->vel, delta_time));
    limit_player_z(self, bsp);
}

void P_update(struct P_Player *self, float delta_time, const struct R_BSP *bsp,
              struct M_ThingVec *things, struct M_MoverVec *movers)
{
    self->moved = false;
    self->picked_up_shotgun = false;
    self->shoot_cd -= delta_time;

    apply_friction(self);

    struct Vec3 forward_force =
        Vec2_to_Vec3(Vec2_mul(P_forward_vec(self), self->move_force));
    struct Vec3 right_force =
        Vec2_to_Vec3(Vec2_mul(P_right_vec(self), self->strafe_force));

    struct Vec3 old_pos = self->pos;

    if (P_key_down(P_KEY_W))
        P_apply_force(self, forward_force);
    if (P_key_down(P_KEY_S))
        P_apply_force(self, Vec3_mul(forward_force, -1.f));
    if (P_key_down(P_KEY_A))
        P_apply_force(self, Vec3_mul(right_force, -1.f));
    if (P_key_down(P_KEY_D))
        P_apply_force(self, right_force);
    if (P_grounded(self, bsp) && P_key_down(P_KEY_SPACE))
        P_apply_force(self, Vec3_mul(Vec3(0.f, 0.f, 1.f), P_PLAYER_JMP_FORCE));

    apply_gravity(self, delta_time);
    update_pos(self, delta_time, bsp);

    for (isize_t i = 0; i < N_COLLISION_PASSES; ++i)
        self->pos = apply_map_collision(old_pos, self->pos, bsp);
    self->pos = apply_things_collision(old_pos, self->pos, things, self);
    // force the player to be inside the map cuz the collision sucks ass
    if (R_get_point_sector(bsp, Vec3_to_Vec2(self->pos)) == NULL)
        self->pos = old_pos;

    self->moved = Vec3_dist(self->pos, old_pos) >= MOVED_EPSILON * delta_time;

    float rot_dist = self->turn_speed * delta_time;
    if (P_key_down(P_KEY_LEFT))
        self->yaw -= rot_dist;
    if (P_key_down(P_KEY_RIGHT))
        self->yaw += rot_dist;

    if (P_key_pressed(P_KEY_ONE))
        self->gun = P_PISTOL;
    if (P_key_pressed(P_KEY_TWO) && self->has_shotgun)
        self->gun = P_SHOTGUN;
    if (P_key_pressed(P_KEY_E))
        P_interact(self, bsp, movers);
    if (P_key_pressed(P_KEY_F))
        P_shoot(self, bsp, things); // haha shoot self
}

bool P_grounded(struct P_Player *self, const struct R_BSP *bsp)
{
    const struct M_Sector *sect =
        R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect)
        return false;

    return Math_approx_eq(self->pos.z, sect->bottom + P_PLAYER_EYE_HEIGHT,
                          GROUNDED_EPSILON);
}

struct Vec2 P_forward_vec(const struct P_Player *self)
{
    struct Vec2 v = Vec2(0.f, 1.f);
    return Vec2_rotate(v, -self->yaw);
}

struct Vec2 P_right_vec(const struct P_Player *self)
{
    struct Vec2 v = Vec2(1.f, 0.f);
    return Vec2_rotate(v, -self->yaw);
}

void P_interact(struct P_Player *self, const struct R_BSP *bsp,
                struct M_MoverVec *movers)
{
    struct Vec2 pos_2d = Vec3_to_Vec2(self->pos);
    struct Vec2 p =
        Vec2_add(pos_2d, Vec2_mul(P_forward_vec(self), INTERACT_DIST));
    struct Math_Line line = Math_Line(pos_2d, p);

    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    struct M_Sector *sect;
    if (!R_line_bsp_intersection(&line, P_bottom(self), P_top(self), bsp, false,
                                 &hit_p, &hit_wall)) {
        hit_p = p;
        sect = R_get_point_sector(bsp, p);
    } else {
        sect = hit_wall.is_portal ? M_portal_dest(&hit_wall, bsp)
                                  : hit_wall.parent;
    }

    if (!sect)
        return;

    sect->activated = !sect->activated;
    struct M_Mover new = M_Mover(sect);
    M_add_mover(movers, &new);
}

static void shoot_pellet(const struct P_Player *self, const struct R_BSP *bsp,
                         struct M_ThingVec *things, struct Vec2 dir,
                         int32_t dmg)
{
    struct Vec2 pos2d = Vec3_to_Vec2(self->pos);
    struct Math_Line line =
        Math_Line(pos2d, Vec2_add(pos2d, Vec2_mul(dir, MAX_SHOOT_DIST)));

    struct Vec2 m_hit_p;
    struct M_Wall m_hit_w;
    bool hit_wall = R_line_bsp_intersection(&line, self->pos.z, self->pos.z,
                                            bsp, true, &m_hit_p, &m_hit_w);

    struct Vec2 hit_p;
    struct M_Thing *hit_thing = M_closest_thing_hit(things, &line, &hit_p);

    if (hit_wall && (!hit_thing || Vec2_dist(m_hit_p, line.start) <
                                       Vec2_dist(hit_p, line.start))) {
        struct M_Thing thing = M_Thing(Vec3(m_hit_p.x, m_hit_p.y, self->pos.z),
                                       M_WALL_PARTICLE_THING);
        if (Vec2_dot(thing.attribs.dir, Math_wall_plane(&m_hit_w).normal) < 0.f)
            thing.attribs.dir = Vec2_mul(thing.attribs.dir, -1.f);

        M_ThingVec_push_back(things, thing);
    } else if (hit_thing) {
        hit_thing->attribs.health -= dmg;
        M_ThingVec_push_back(things,
                             M_Thing(Vec3(hit_p.x, hit_p.y, hit_thing->pos.z),
                                     M_BLOOD_PARTICLE_THING));
    }
}

void P_shoot(struct P_Player *self, const struct R_BSP *bsp,
             struct M_ThingVec *things)
{
    if (self->shoot_cd > 0.f)
        return;

    struct P_GunInfo info = P_get_gun_info(self->gun);
    self->shoot_cd = info.fire_cd;

    for (isize_t i = 0; i < info.n_pellets; ++i) {
        float angle_off = Math_mix(-info.hor_spread / 2.f,
                                   info.hor_spread / 2.f, RNG_normalized());
        struct Vec2 dir = Vec2_rotate(P_forward_vec(self), angle_off);
        shoot_pellet(self, bsp, things, dir, info.pellet_dmg);
    }
}

static void set_dmg_palette(int32_t dmg)
{
    // the screen gets more and more red the more damage you take

    isize_t n_dmg_pals = (R_LAST_DMG_PALETTE - R_FIRST_DMG_PALETTE) + 1;

    int32_t inc = 100 / n_dmg_pals;
    isize_t new = R_FIRST_DMG_PALETTE + dmg / inc;
    new = MATH_CLAMP(new, R_FIRST_DMG_PALETTE, R_LAST_DMG_PALETTE);
    float time = ((float)(new - R_FIRST_DMG_PALETTE + 1) / n_dmg_pals) * 2.f;

    R_change_palette(new, time);
}

void P_take_dmg(struct P_Player *self, int32_t dmg)
{
    set_dmg_palette(dmg);

    self->armor -= dmg / 2;
    self->health -= dmg / 2;

    if (self->armor < 0) {
        self->health -= -self->armor;
        self->armor = 0;
    }
}
