#include "t_ticks.h"
#include "../include/timing.h"

long long T_get_ms_tick(void)
{
    return Timing_ns() / 1000000;
}
