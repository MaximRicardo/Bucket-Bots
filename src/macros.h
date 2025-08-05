#pragma once

#include "isize.h"

#ifdef __GNUC__
#define ATTRIBUTE(x) __attribute__(x)
#else
#define ATTRIBUTE(x)
#endif

#define ARR_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
#define S_ARR_LEN(arr) (isize_t)(sizeof(arr) / sizeof((arr)[0]))
