#include "r_font.h"
#include <stdint.h>

uint8_t R_font_bitmaps[R_N_CHARS][R_CHAR_HEIGHT] =
#include "font.data"
    ;

bool R_active_char_pixel(char c, struct Vec2i pos)
{
    uint8_t *bitmap = R_font_bitmaps[c - R_BITMAP_ASCII_FIRST];

    int32_t mir_x = R_CHAR_WIDTH - pos.x - 1;
    return (bitmap[pos.y] >> mir_x) & 0x1;
}
