#include "err_funcs.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void Err_crash(const char *restrict fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    printf("fatal error: ");
    vprintf(fmt, args);

    va_end(args);

    exit(1);
}
