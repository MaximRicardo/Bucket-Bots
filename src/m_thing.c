#include "m_thing.h"
#include "idx_index.h"
#include "isize.h"
#include "m_sector.h"
#include "macros.h"
#include "math_aabb.h"
#include "math_funcs.h"
#include "math_line.h"
#include "math_plane.h"
#include "math_vals.h"
#include "p_player.h"
#include "r_bsp.h"
#include "r_def.h"
#include "r_lighting.h"
#include "r_palette.h"
#include "random.h"
#include "tx_tex.h"
#include "vec2.h"
#include "vec2i.h"
#include "vec3.h"
#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const struct Vec2 bucket_size = {.x = 1.f, .y = 1.f};
static const struct Vec2 knight_size = {.x = 1.25f, .y = 2.5f};
static const struct Vec2 shotgun_pickup_size = {.x = 1.f, .y = 1.f};
static const struct Vec2 enemy_fireball_size = {.x = 1.f, .y = 1.f};
static const struct Vec2 blood_particle_size = {.x = 0.1f, .y = 0.1f};
static const struct Vec2 wall_particle_size = {.x = 0.1f, .y = 0.1f};

static const float enemy_switch_dir_cd = 2.f;
static const float default_health = FLT_MAX; // unkillable
static const float knight_max_health = 50.f;
static const float fireball_max_health = 100.f; // fireballs can be prematurely
                                                // exploded
static const float blood_particle_max_health = 0.5f;
static const float wall_particle_max_health = 0.5f;
static const isize_t death_0_tex_idx = 8;
static const isize_t death_1_tex_idx = 12;
static const float death_anim_length = 1.f;
static const float enemy_aggro_radius = 10.f;
static const float explosion_radius = 2.f;
static const int32_t explosion_damage = 25;

static const float knight_max_attack_cd = 3.f;

static const float knight_speed = 2.f;
static const float fireball_speed = 5.f;

static const bool monster_infighting = false;

static void set_pickup_palette(void)
{
    // the screen gets more and more yellow the more items u pick up

    isize_t cur_pal = R_cur_palette_idx();
    isize_t new_pal;
    if (cur_pal == R_DEFAULT_PALETTE)
        new_pal = R_FIRST_PICKUP_PALETTE;
    else if (cur_pal == R_LAST_PICKUP_PALETTE)
        new_pal = R_LAST_PICKUP_PALETTE;
    else if (cur_pal >= R_FIRST_PICKUP_PALETTE &&
             cur_pal < R_LAST_PICKUP_PALETTE)
        new_pal = cur_pal + 1;
    else
        return;

    R_change_palette(new_pal, 0.25f);
}

static bool dummy_pickup(struct M_Thing *self, struct P_Player *player)
{
    (void)self;
    (void)player;
    return false;
}

static bool pickup_bucket(struct M_Thing *self, struct P_Player *player)
{
    if (player->armor >= player->max_armor)
        return true;
    set_pickup_palette();

    self->disabled = true;
    player->armor = MATH_MIN(player->armor + 25, player->max_armor);
    return true;
}

static bool pickup_shotgun(struct M_Thing *self, struct P_Player *player)
{
    if (player->has_shotgun)
        return true;
    set_pickup_palette();

    self->disabled = true;
    player->has_shotgun = true;
    player->picked_up_shotgun = true;
    return true;
}

static bool pickup_lvl_end(struct M_Thing *self, struct P_Player *player)
{
    (void)self;

    player->reached_end = true;
    return true;
}

static void dummy_move(struct M_Thing *self, struct P_Player *player,
                       struct M_ThingVec *things, const struct R_BSP *bsp,
                       float delta_time)
{
    (void)self;
    (void)player;
    (void)things;
    (void)bsp;
    (void)delta_time;
}

static bool check_map_collision(const struct M_Thing *self, struct Vec3 new_pos,
                                const struct R_BSP *bsp)
{
    struct Math_AABB2D old_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(self->pos),
        Vec2(self->attribs.size.x / 2.f, self->attribs.size.x / 2.f));
    struct Vec2 movdist_2d = Vec3_to_Vec2(Vec3_sub(new_pos, self->pos));

    float bottom =
        self->pos.z - self->attribs.size.y / 2.f + P_PLAYER_LEDGE_CLIMB_HEIGHT;
    float top = self->pos.z + self->attribs.size.y / 2.f;

    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    return R_moving_aabb2d_bsp_intersection(&old_box, movdist_2d, bottom, top,
                                            bsp, true, &hit_p, &hit_wall);
}

static bool above_thing(const struct M_Thing *self, struct Vec3 new_pos,
                        const struct M_Thing *other)
{
    float half_h = self->attribs.size.y / 2.f;

    float self_bottom = MATH_MIN(self->pos.z - half_h, new_pos.z - half_h);

    float other_top = other->pos.z + other->attribs.size.y / 2.f;
    return self_bottom > other_top;
}

static bool below_thing(const struct M_Thing *self, struct Vec3 new_pos,
                        const struct M_Thing *other)
{
    float half_h = self->attribs.size.y / 2.f;

    float self_top = MATH_MAX(self->pos.z + half_h, new_pos.z + half_h);
    float other_bottom = other->pos.z - other->attribs.size.y / 2.f;
    return self_top < other_bottom;
}

static bool check_thing_collision(const struct M_Thing *self,
                                  struct Vec3 new_pos,
                                  const struct M_Thing *other)
{
    if (other->disabled || !other->attribs.has_collision)
        return false;

    if (above_thing(self, new_pos, other) || below_thing(self, new_pos, other))
        return false;

    struct Math_AABB2D old_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(self->pos),
        Vec2(self->attribs.size.x, self->attribs.size.x));
    struct Vec2 movdist_2d = Vec3_to_Vec2(Vec3_sub(new_pos, self->pos));

    struct Math_AABB2D other_box = Math_AABB2D_from_center(
        Vec3_to_Vec2(other->pos),
        Vec2(other->attribs.size.x, other->attribs.size.x));

    struct Vec2 hit_p;
    struct Math_Plane hit_plane;
    return Math_aabb2d_collision(&old_box, movdist_2d, &other_box, &hit_p,
                                 &hit_plane);
}

static bool check_things_collision(const struct M_Thing *self,
                                   struct Vec3 new_pos,
                                   const struct M_ThingVec *things,
                                   bool ignore_parent)
{
    for (isize_t i = 0; i < things->size; ++i) {
        if (&things->elems[i] == self)
            continue;
        if (ignore_parent && &things->elems[i] == self->attribs.parent)
            continue;

        if (check_thing_collision(self, new_pos, &things->elems[i]))
            return true;
    }

    return false;
}

static bool check_player_collision(const struct M_Thing *self,
                                   struct Vec3 new_pos,
                                   const struct P_Player *player)
{
    struct M_Thing p_thing;
    p_thing.pos = player->pos;
    // assumes the player hitbox is actually large in the x and y axes
    p_thing.attribs.size = Vec2(P_HITBOX_SIZE.x, P_HITBOX_SIZE.z);
    p_thing.disabled = false;
    p_thing.dead = false;
    p_thing.attribs.has_collision = true;

    return check_thing_collision(self, new_pos, &p_thing);
}

static struct Vec2 gen_new_enemy_dir(const struct M_Thing *self,
                                     const struct P_Player *player)
{
    struct Vec2 dir_to_pl = Vec2_normalize(
        Vec2_sub(Vec3_to_Vec2(player->pos), Vec3_to_Vec2(self->pos)));

    // quick and dirty way to give the enemy a 50% chance to go towards the
    // player
    struct Vec2 dirs[] = {Vec2(1.f, 0.f),  Vec2(-1.f, 0.f), Vec2(0.f, 1.f),
                          Vec2(0.f, -1.f), dir_to_pl,       dir_to_pl,
                          dir_to_pl,       dir_to_pl};

    isize_t idx = RNG_in_range(0, S_ARR_LEN(dirs) - 1);
    return Vec2_normalize(dirs[idx]);
}

static void move_knight(struct M_Thing *self, struct P_Player *player,
                        struct M_ThingVec *things, const struct R_BSP *bsp,
                        float delta_time)
{
    if (self->attribs.switch_dir_cd <= 0.f) {
        self->attribs.dir = gen_new_enemy_dir(self, player);
        self->attribs.switch_dir_cd = enemy_switch_dir_cd;
    } else {
        self->attribs.switch_dir_cd -= delta_time;
    }

    struct Vec3 new_pos = Vec3_add(
        self->pos,
        Vec2_to_Vec3(Vec2_mul(self->attribs.dir, delta_time * knight_speed)));

    if (check_map_collision(self, new_pos, bsp))
        return;
    else if (check_things_collision(self, new_pos, things, false))
        return;
    else if (check_player_collision(self, new_pos, player))
        return;

    self->pos = new_pos;
}

// TODO: prevent explosions from affecting through walls
static void explode_fireball(struct M_Thing *self, struct P_Player *player,
                             struct M_ThingVec *things)
{
    if (Vec3_dist(self->pos, player->pos) < explosion_radius)
        P_take_dmg(player, explosion_damage);

    if (monster_infighting) {
        for (isize_t i = 0; i < things->size; ++i) {
            struct M_Thing *other = &things->elems[i];

            if (Vec3_dist(self->pos, other->pos) < explosion_radius)
                other->attribs.health -= explosion_damage;
        }
    }
}

static void move_fireball(struct M_Thing *self, struct P_Player *player,
                          struct M_ThingVec *things, const struct R_BSP *bsp,
                          float delta_time)
{
    if (Math_approx_eq(Vec2_length(self->attribs.dir), 0.f, 0.1f))
        self->attribs.dir = Vec2_normalize(
            Vec2_sub(Vec3_to_Vec2(player->pos), Vec3_to_Vec2(self->pos)));

    struct Vec3 new_pos = Vec3_add(
        self->pos,
        Vec2_to_Vec3(Vec2_mul(self->attribs.dir, delta_time * fireball_speed)));

    bool collided = check_map_collision(self, new_pos, bsp) ||
                    check_things_collision(self, new_pos, things, true) ||
                    check_player_collision(self, new_pos, player);

    if (collided) {
        explode_fireball(self, player, things);
        self->attribs.health = 0.f;
    } else {
        self->pos = new_pos;
    }
}

static void move_particle(struct M_Thing *self, struct P_Player *player,
                          struct M_ThingVec *things, const struct R_BSP *bsp,
                          float delta_time)
{
    (void)player;
    (void)things;
    (void)bsp;

    self->pos = Vec3_add(
        self->pos, Vec2_to_Vec3(Vec2_mul(self->attribs.dir, delta_time * 5.f)));

    // makes the particle automatically dissapear after some time
    self->attribs.health -= delta_time;
}

static void dummy_attack(struct M_Thing *self, struct P_Player *player,
                         struct M_ThingVec *things, const struct R_BSP *bsp)
{
    (void)self;
    (void)player;
    (void)things;
    (void)bsp;
}

static void attack_knight(struct M_Thing *self, struct P_Player *player,
                          struct M_ThingVec *things, const struct R_BSP *bsp)
{
    (void)player;

    self->attribs.attack_cd = knight_max_attack_cd;

    struct Vec2 dir_to_pl = Vec2_normalize(
        Vec2_sub(Vec3_to_Vec2(player->pos), Vec3_to_Vec2(self->pos)));
    struct Vec3 start_pos = Vec3_add(self->pos, Vec2_to_Vec3(dir_to_pl));
    struct M_Thing new = M_Thing(start_pos, M_ENEMY_FIREBALL_THING);

    // make sure we're not summoning a fireball through a wall
    // NOTE: doesn't seem to work
    struct Math_Line line =
        Math_Line(Vec3_to_Vec2(self->pos), Vec3_to_Vec2(start_pos));
    float bottom = new.pos.z - new.attribs.size.y / 2.f;
    float top = new.pos.z + new.attribs.size.y / 2.f;
    struct Vec2 hit_p;
    struct M_Wall hit_wall;
    if (R_line_bsp_intersection(&line, bottom, top, bsp, true, &hit_p,
                                &hit_wall))
        return;

    new.attribs.parent = self;
    M_ThingVec_push_back(things, new);
}

struct M_ThingAttribs M_ThingAttribs(enum M_ThingType type)
{
    struct M_ThingAttribs ret;

    switch (type) {

    case M_BUCKET_THING:
        ret.size = bucket_size;
        ret.base_tex = 0;
        ret.next_base_tex = 0;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = true;
        ret.has_collision = false;
        ret.pickup = pickup_bucket;
        ret.move = dummy_move;
        ret.switch_dir_cd = 0.f;
        ret.dir = Vec2(0.f, 0.f);
        ret.health = default_health;
        ret.erase_on_death = false;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        ret.parent = NULL;
        break;

    case M_KNIGHT_THING:
        ret.size = knight_size;
        ret.base_tex = 4;
        ret.next_base_tex = 4;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = true;
        ret.has_collision = true;
        ret.pickup = dummy_pickup;
        ret.move = move_knight;
        ret.switch_dir_cd = enemy_switch_dir_cd;
        ret.dir = Vec2(0.f, 0.f);
        ret.health = knight_max_health;
        ret.erase_on_death = false;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = attack_knight;
        ret.parent = NULL;
        break;

    case M_SHOTGUN_THING:
        ret.size = shotgun_pickup_size;
        ret.base_tex = 24;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = true;
        ret.has_collision = false;
        ret.pickup = pickup_shotgun;
        ret.move = dummy_move;
        ret.switch_dir_cd = FLT_MAX;
        ret.dir = Vec2(0.f, 0.f);
        ret.health = default_health;
        ret.erase_on_death = false;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        break;

    case M_LEVEL_END:
        ret.size = Vec2(1.f, 1.f);
        ret.base_tex = 32;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = true;
        ret.has_collision = false;
        ret.pickup = pickup_lvl_end;
        ret.move = dummy_move;
        ret.switch_dir_cd = FLT_MAX;
        ret.dir = Vec2(0.f, 0.f);
        ret.health = FLT_MAX;
        ret.erase_on_death = false;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        ret.parent = NULL;
        break;

    case M_ENEMY_FIREBALL_THING:
        ret.size = enemy_fireball_size;
        ret.base_tex = 28;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = false;
        ret.has_collision = true;
        ret.pickup = dummy_pickup;
        ret.move = move_fireball;
        ret.switch_dir_cd = FLT_MAX;
        ret.dir = Vec2(0.f, 0.f); // initialized in the move function
        ret.health = fireball_max_health;
        ret.erase_on_death = false;
        ret.erase_on_death_sec_anim = true;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        ret.parent = NULL;
        break;

    case M_BLOOD_PARTICLE_THING:
        ret.size = blood_particle_size;
        ret.base_tex = 16;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = false;
        ret.has_collision = false;
        ret.pickup = dummy_pickup;
        ret.move = move_particle;
        ret.switch_dir_cd = FLT_MAX;
        ret.dir = Vec2_normalize(Vec2((int8_t)RNG_gen(), (int8_t)RNG_gen()));
        ret.health = blood_particle_max_health;
        ret.erase_on_death = true;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        ret.parent = NULL;
        break;

    case M_WALL_PARTICLE_THING:
        ret.size = wall_particle_size;
        ret.base_tex = 20;
        ret.update_tex_cd = FLT_MAX;
        ret.has_gravity = false;
        ret.has_collision = false;
        ret.pickup = dummy_pickup;
        ret.move = move_particle;
        ret.switch_dir_cd = FLT_MAX;
        ret.dir = Vec2_normalize(Vec2((int8_t)RNG_gen(), (int8_t)RNG_gen()));
        ret.health = wall_particle_max_health;
        ret.erase_on_death = true;
        ret.erase_on_death_sec_anim = false;
        ret.attack_cd = 0.f;
        ret.attack = dummy_attack;
        ret.parent = NULL;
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
    ret.dead = false;
    ret.aggrod = false;
    ret.type = type;
    ret.attribs = M_ThingAttribs(ret.type);
    return ret;
}

isize_t M_cur_thing_tex(const struct M_Thing *self,
                        const struct P_Player *player)
{
    if (Math_approx_eq(Vec2_length(self->attribs.dir), 0.f, 0.1f))
        return self->attribs.base_tex;

    struct Vec3 rel_p_pos = Vec3_sub(player->pos, self->pos);
    float p_angle = atan2f(rel_p_pos.y, rel_p_pos.x);
    float dir_angle = atan2f(self->attribs.dir.y, self->attribs.dir.x);
    p_angle -= dir_angle;

    // the boundaries are 45 degrees off
    p_angle += MATH_PI / 4.f;

    if (p_angle < 0.f)
        p_angle += MATH_PI * 2.f;

    if (p_angle < MATH_PI * 0.5f)
        return self->attribs.base_tex;
    else if (p_angle < MATH_PI * 1.f)
        return self->attribs.base_tex + 1;
    else if (p_angle < MATH_PI * 1.5f)
        return self->attribs.base_tex + 2;
    else
        return self->attribs.base_tex + 3;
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
    struct Vec2i phys_tx = Tx_norm_to_phys(tex, tx_pos);
    isize_t txl = Idx_2d_to_1d(phys_tx, tex->width);
    assert(txl < Tx_n_texels(tex) && txl >= 0);

    if (tex->texels[txl] == R_TRANSPARENT_IDX)
        return;

    isize_t idx = Idx_2d_to_1d(px, R_scr_width);
    if (frame->px_depths[idx] <= depth)
        return;
    frame->px_depths[idx] = depth;

    frame->pixels[idx] =
        R_cur_palette[R_apply_lighting(tex->texels[txl], depth, sect)];
}

void M_render_thing(const struct M_Thing *self, const struct P_Player *player,
                    struct R_Frame *frame, const struct Tx_Tex *texs,
                    const struct R_BSP *bsp)
{
    const struct M_Sector *sect =
        R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect || !sect->visible)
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

            isize_t tex = M_cur_thing_tex(self, player);
            render_px(Vec2i(x, y), Vec2(t_x, t_y), &texs[tex], frame, depth,
                      sect);
        }
    }
}

struct Math_AABB2D M_thing_aabb2d(const struct M_Thing *self)
{
    return Math_AABB2D_from_center(
        Vec3_to_Vec2(self->pos),
        Vec2(self->attribs.size.x, self->attribs.size.y));
}

static void apply_gravity(struct M_Thing *self, const struct R_BSP *bsp)
{
    // TODO: actually implement this properly

    struct M_Sector *sect = R_get_point_sector(bsp, Vec3_to_Vec2(self->pos));
    if (!sect)
        return;

    self->pos.z = sect->bottom + self->attribs.size.y / 2.f;
}

static bool check_if_aggrod(const struct M_Thing *self,
                            const struct P_Player *player)
{
    // these types are always aggrod
    if (self->type == M_ENEMY_FIREBALL_THING)
        return true;

    return Vec2_dist(Vec3_to_Vec2(self->pos), Vec3_to_Vec2(player->pos)) <
           enemy_aggro_radius;
}

void M_update_thing(struct M_Thing *self, struct P_Player *player,
                    struct M_ThingVec *things, const struct R_BSP *bsp,
                    float delta_time)
{
    if (!self->aggrod)
        self->aggrod = check_if_aggrod(self, player);

    self->attribs.update_tex_cd -= delta_time;
    if (self->attribs.update_tex_cd <= 0.f) {
        self->attribs.update_tex_cd = FLT_MAX;
        self->attribs.base_tex = self->attribs.next_base_tex;
    }

    if (self->disabled)
        return;

    if (self->attribs.health <= 0) {
        self->disabled = true;
        self->dead = true;
        self->attribs.base_tex = death_0_tex_idx;
        self->attribs.next_base_tex = death_1_tex_idx;
        self->attribs.update_tex_cd = death_anim_length;
        return;
    }

    if (self->attribs.has_gravity) {
        apply_gravity(self, bsp);
    }

    if (self->aggrod) {
        self->attribs.move(self, player, things, bsp, delta_time);
        if (self->attribs.attack_cd <= 0.f)
            self->attribs.attack(self, player, things, bsp);
        else
            self->attribs.attack_cd -= delta_time;
    }
}

void M_update_things(struct M_ThingVec *things, struct P_Player *player,
                     const struct R_BSP *bsp, float delta_time)
{
    for (isize_t i = things->size - 1; i >= 0; --i) {
        M_update_thing(&things->elems[i], player, things, bsp, delta_time);

        bool erase = false;
        if (!things->elems[i].attribs.erase_on_death)
            erase = things->elems[i].disabled && !things->elems[i].dead;
        else
            erase = things->elems[i].disabled || things->elems[i].dead;

        erase |= things->elems[i].attribs.erase_on_death_sec_anim &&
                 things->elems[i].dead &&
                 things->elems[i].attribs.base_tex == death_1_tex_idx;

        if (erase)
            M_ThingVec_erase(things, i, NULL);
    }
}

struct M_Thing *M_closest_thing_hit(const struct M_ThingVec *things,
                                    const struct Math_Line *line,
                                    struct Vec2 *hit_p)
{
    const struct M_Thing *closest = NULL;
    float closest_d = FLT_MAX;

    for (isize_t i = 0; i < things->size; ++i) {
        const struct M_Thing *thing = &things->elems[i];
        if (thing->disabled || !thing->attribs.has_collision)
            continue;

        struct Math_AABB2D box = M_thing_aabb2d(thing);
        struct Vec2 p;
        if (!Math_line_aabb2d_intersection(line, &box, &p))
            continue;

        float dist = Vec2_dist(line->start, p);
        if (dist < closest_d) {
            *hit_p = p;
            closest = thing;
            closest_d = dist;
        }
    }

    // fuck you const correctness
    return (struct M_Thing *)closest;
}

DEFINE_VECTORIMPL_FUNCS(M_ThingVec, struct M_Thing)
