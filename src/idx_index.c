#include "idx_index.h"
#include "isize.h"

isize_t Idx_2d_to_1d(struct Vec2i pos, isize_t width)
{
    return pos.y * width + pos.x;
}
