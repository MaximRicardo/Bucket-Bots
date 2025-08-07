#pragma once

// functions for printing to a frame buffer

#include "color.h"
#include "macros.h"
#include "r_frame.h"
#include "vec2i.h"

extern struct ColorRGBA R_txt_color;

// the position is measured in pixels
extern struct Vec2i R_txt_cursor;

bool R_char_drawable(char c);
void R_putchar(struct R_Frame *frame, int c);
void R_puts(struct R_Frame *frame, const char *str);
ATTRIBUTE((format(printf, 2, 3)))
void R_printf(struct R_Frame *frame, const char *restrict fmt, ...);
