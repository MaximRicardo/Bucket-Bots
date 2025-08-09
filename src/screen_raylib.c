#ifdef USE_RAYLIB

#include "r_def.h"
#include "screen.h"
#include <raylib.h>
#include <stdlib.h>

struct ScreenInfo {

    Texture screen_tex;
};

static Texture init_scr_tex(void)
{
    Image img = GenImageColor(R_scr_width, R_scr_height, BLACK);
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    Texture scr_tex = LoadTextureFromImage(img);

    UnloadImage(img);
    return scr_tex;
}

static void resize_scr_tex(Texture *scr_tex)
{
    UnloadTexture(*scr_tex);
    *scr_tex = init_scr_tex();
}

struct Screen Screen(const char *title)
{
    struct Screen scr;
    scr.info = malloc(sizeof(*scr.info));

    SetTraceLogLevel(LOG_ERROR);
    InitWindow(R_scr_up_width, R_scr_up_height, title);

    scr.info->screen_tex = init_scr_tex();

    last_scr = &scr;
    return scr;
}

void Screen_deinit(struct Screen *self)
{
    UnloadTexture(self->info->screen_tex);
    free(self->info);
    CloseWindow();
}

void Scr_update(struct Screen *self, const void *pixels)
{
    Rectangle src = {0.f, (float)R_scr_height, (float)R_scr_width,
                     (float)R_scr_height};
    Rectangle dest = {0.f, 0.f, (float)R_scr_up_width, (float)R_scr_up_height};

    UpdateTexture(self->info->screen_tex, pixels);

    BeginDrawing();
    DrawTexturePro(self->info->screen_tex, src, dest, (Vector2){0.f, 0.f}, 0.f,
                   WHITE);
    EndDrawing();
}

void Scr_update_resolution(struct Screen *self)
{
    resize_scr_tex(&self->info->screen_tex);
    SetWindowSize(R_scr_up_width, R_scr_up_height);
}

bool Scr_should_close(const struct Screen *self)
{
    (void)self;
    return WindowShouldClose();
}

extern struct Screen *last_scr = NULL;

#endif
