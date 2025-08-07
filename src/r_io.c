#include "r_io.h"
#include "color.h"
#include "err_funcs.h"
#include "idx_index.h"
#include "isize.h"
#include "r_def.h"
#include "r_font.h"
#include "r_frame.h"
#include "vec2i.h"
#include <assert.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

struct ColorRGBA R_txt_color = {.r = 255, .g = 255, .b = 255, .a = 255};

struct Vec2i R_txt_cursor = {.x = 0, .y = 0};

struct Vec2i cursor_max(void)
{
    return Vec2i(R_scr_width - R_CHAR_WIDTH - 1,
                 R_scr_height - R_CHAR_HEIGHT - 1);
}

bool R_char_drawable(char c)
{
    return c >= R_BITMAP_ASCII_FIRST && c <= R_BITMAP_ASCII_LAST;
}

static void render_letter(struct R_Frame *frame, char c)
{
    assert(R_char_drawable(c));

    struct Vec2i start = R_txt_cursor;
    struct Vec2i end = Vec2i_add(start, Vec2i(R_CHAR_WIDTH, R_CHAR_HEIGHT));

    for (int32_t y = start.y; y < end.y; ++y) {
        for (int32_t x = start.x; x < end.x; ++x) {
            if (!R_active_char_pixel(c, Vec2i_sub(Vec2i(x, y), start)))
                continue;

            isize_t idx = Idx_2d_to_1d(Vec2i(x, y), R_scr_width);
            frame->pixels[idx] = R_txt_color;
        }
    }
}

static void new_line(void)
{
    R_txt_cursor.x = 0;
    R_txt_cursor.y += R_CHAR_HEIGHT;
    if (R_txt_cursor.y >= cursor_max().y)
        Err_crash("text cursor went out of bounds at (%" PRId32 ", %" PRId32
                  ")\n",
                  R_txt_cursor.x, R_txt_cursor.y);
}

static void inc_cursor(void)
{
    if (R_txt_cursor.x < cursor_max().x)
        R_txt_cursor.x += R_CHAR_WIDTH;
    else
        new_line();
}

static void print_letter(struct R_Frame *frame, char c)
{
    render_letter(frame, c);
    inc_cursor();
}

void R_putchar(struct R_Frame *frame, int c)
{
    if (c == '\0')
        return;
    else if (c == '\r')
        R_txt_cursor.x = 0;
    else if (c == '\n')
        new_line();
    else if (R_char_drawable(c))
        print_letter(frame, c);
    else
        Err_crash(
            "tried to print an unsupported character 0x%02x to the screen\n",
            c);
}

static void print_str(struct R_Frame *frame, const char *str)
{
    char c;
    while ((c = *(str++)) != '\0')
        R_putchar(frame, c);
}

void R_puts(struct R_Frame *frame, const char *str)
{
    print_str(frame, str);
    new_line();
}

// NOTE: DOES *NOT* MODIFY ARGS
static int get_printf_len(const char *restrict fmt, va_list *args)
{
    va_list args_cpy;
    va_copy(args_cpy, *args);
    int len = vsnprintf(NULL, 0, fmt, args_cpy);
    va_end(args_cpy);

    return len;
}

void R_printf(struct R_Frame *frame, const char *restrict fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    int len = get_printf_len(fmt, &args);

    char *str = malloc((len + 1) * sizeof(*str));
    vsprintf(str, fmt, args);

    print_str(frame, str);

    free(str);
    va_end(args);
}
