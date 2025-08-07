#include "m_load.h"
#include "f_funcs.h"
#include "isize.h"
#include "m_sector.h"
#include "m_thing.h"
#include "m_wall.h"
#include "macros.h"
#include "p_player.h"
#include "tx_tex.h"
#include "vec2.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const textures_header = "[TEXTURES]";
static const char *const sector_header = "[SECTOR]";
static const char *const player_header = "[PLAYER]";
static const char *const sprites_header = "[SPRITES]";
static const char *const headers[] = {textures_header, sector_header,
                                      player_header, sprites_header};

static const char *skip_whitespace(const char *str)
{
    isize_t i;
    for (i = 0; str[i] != '\0'; ++i) {
        if (!isspace(str[i]))
            break;
    }

    return &str[i];
}

static bool skip_line(const char *line)
{
    return line[0] == '#' || line[0] == '\0';
}

static char *get_tex_path(const char *line, const char *base_dir)
{
    // should be enough memory
    char *rel_path = malloc(16384 * sizeof(*rel_path));
    sscanf(line, "%s", rel_path);

    char *path =
        malloc((strlen(rel_path) + strlen(base_dir) + 1) * sizeof(*path));
    strcpy(path, base_dir);
    strcat(path, rel_path);

    free(rel_path);
    return path;
}

static const char *peek_next_line(const char *line)
{
    return line + strlen(line) + 1;
}

static bool line_is_header(const char *line)
{
    for (isize_t i = 0; i < S_ARR_LEN(headers); ++i) {
        if (strncmp(line, headers[i], strlen(headers[i])) == 0)
            return true;
    }

    return false;
}

static void read_textures(struct Tx_TexVec *texs, const char *base_dir)
{
    const char *line = strtok(NULL, "\n");
    while (line) {
        line = skip_whitespace(line);

        if (skip_line(line)) {
            goto iter_end;
        } else {
            char *path = get_tex_path(line, base_dir);
            Tx_TexVec_push_back(texs, Tx_Tex(path));
            free(path);
        }

    iter_end:
        if (line_is_header(skip_whitespace(peek_next_line(line))))
            break;
        line = strtok(NULL, "\n");
    }
}

static void read_player_info(struct P_Player *player)
{
    const char *line = strtok(NULL, "\n");
    while (line) {
        line = skip_whitespace(line);

        if (skip_line(line)) {
            goto iter_end;
        } else {
            sscanf(line, "%f %f", &player->pos.x, &player->pos.y);
        }

    iter_end:
        if (line_is_header(skip_whitespace(peek_next_line(line))))
            break;
        line = strtok(NULL, "\n");
    }
}

static void read_sprites(struct M_ThingVec *things)
{
    printf("reading sprites\n");

    const char *line = strtok(NULL, "\n");
    while (line) {
        line = skip_whitespace(line);

        if (skip_line(line)) {
            goto iter_end;
        } else {
            struct Vec2 pos;
            int type;
            sscanf(line, "%f %f %d", &pos.x, &pos.y, &type);
            M_ThingVec_push_back(things, M_Thing(Vec2_to_Vec3(pos), type));
        }

    iter_end:
        if (line_is_header(skip_whitespace(peek_next_line(line))))
            break;
        line = strtok(NULL, "\n");
    }

    printf("done reading sprites\n");
}

static struct Vec2 set_wall_tex_scale(struct Vec2 start, struct Vec2 end,
                                      const struct M_Sector *parent,
                                      bool tex_stretches_hor,
                                      bool tex_stretches_ver)
{
    struct Vec2 ret;
    ret.x = tex_stretches_hor ? Vec2_dist(start, end) : 2.f;
    ret.y = tex_stretches_ver ? parent->top - parent->bottom : 2.f;
    return ret;
}

static void read_sector(struct M_SectorVec *sects)
{
    const char *line = strtok(NULL, "\n");
    isize_t n = 0;
    // default init to allocate all the required vectors and such.
    // also errors whenver i change anything in M_Sector and forget to update
    // this function which is a nice reminder to.
    struct M_Sector new = M_Sector(0.f, 0.f, 0.f, 0.f, 0.f, 0, 0);
    isize_t n_walls = -1;
    while (line) {
        if (skip_line(line)) {
            goto iter_end;
        } else if (n == 0) {
            sscanf(line, "%f %f %f %f %f", &new.a_bottom, &new.a_top,
                   &new.b_bottom, &new.b_top, &new.move_speed);
            new.top = new.a_top;
            new.bottom = new.a_bottom;
        } else if (n == 1) {
            sscanf(line, "%" ISIZE_FMT, &new.floor_tex);
        } else if (n == 2) {
            sscanf(line, "%" ISIZE_FMT, &new.ceil_tex);
        } else if (n == 3) {
            sscanf(line, "%f", &new.brightness);
        } else if (n == 4) {
            sscanf(line, "%" ISIZE_FMT, &n_walls);
        } else if (n >= 5) {
            struct Vec2 start, end;
            int is_portal;
            int render_portal_wall; // unused
            isize_t tex;
            int tex_stretches_hor, tex_stretches_ver;
            sscanf(line, "%f %f %f %f %d %d %" ISIZE_FMT " %d %d", &start.x,
                   &start.y, &end.x, &end.y, &is_portal, &render_portal_wall,
                   &tex, &tex_stretches_hor, &tex_stretches_ver);
            struct Vec2 scale = set_wall_tex_scale(
                start, end, &new, tex_stretches_hor, tex_stretches_ver);
            // the wall parents will be set later
            M_WallVec_push_back(&new.walls,
                                M_Wall(start, end, tex, Vec2(0.f, 0.f), scale,
                                       is_portal, NULL));
        }

        ++n;
    iter_end:
        if (line_is_header(skip_whitespace(peek_next_line(line))))
            break;
        line = strtok(NULL, "\n");
    }

    M_SectorVec_push_back(sects, new);
}

static void set_wall_parents(struct M_SectorVec *sects)
{
    for (isize_t i = 0; i < sects->size; ++i) {
        struct M_Sector *sect = &sects->elems[i];
        for (isize_t j = 0; j < sect->walls.size; ++j) {
            sect->walls.elems[j].parent = sect;
        }
    }
}

void M_load(const char *path, struct M_SectorVec *sects, struct Tx_TexVec *texs,
            struct M_ThingVec *things, struct P_Player *player)
{
    char *dir = F_get_file_dir(path);
    char *src = F_file_to_str(path);

    const char *line = strtok(src, "\n");
    while (line) {
        line = skip_whitespace(line);

        if (skip_line(line))
            goto iter_end;
        else if (strncmp(line, textures_header, strlen(textures_header)) == 0)
            read_textures(texs, dir);
        else if (strncmp(line, sector_header, strlen(sector_header)) == 0)
            read_sector(sects);
        else if (strncmp(line, player_header, strlen(player_header)) == 0)
            read_player_info(player);
        else if (strncmp(line, sprites_header, strlen(sprites_header)) == 0)
            read_sprites(things);

    iter_end:
        line = strtok(NULL, "\n");
    }

    set_wall_parents(sects);

    free(src);
    free(dir);
}
