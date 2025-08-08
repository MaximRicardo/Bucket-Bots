#pragma once

#include "math_line.h"
#include <stdint.h>

struct R_Visplane {

    int32_t start_y;
    int32_t height;
    struct Math_Linei *spans;
};
