#pragma once

#include <stdbool.h>

struct ScreenInfo;

struct Screen {

    struct ScreenInfo *info;
};

struct Screen Screen(const char *title);
void Screen_deinit(struct Screen *self);

/* expects an R8G8B8A8 format */
void Scr_update(struct Screen *self, const void *pixels);
/* must be called whenever the resolution is changed */
void Scr_update_resolution(struct Screen *self);
bool Scr_should_close(const struct Screen *self);

// ONLY USED TO SHOW RENDERING STEP BY STEP
extern struct Screen *last_scr;
