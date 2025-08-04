#pragma once

#include "macros.h"

ATTRIBUTE((format(printf, 1, 2)))
ATTRIBUTE((noreturn))
void Err_crash(const char *restrict fmt, ...);
