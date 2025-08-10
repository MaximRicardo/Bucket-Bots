#include "mn_info.h"

struct Mn_MenuInfo Mn_MenuInfo(void)
{
    struct Mn_MenuInfo ret;
    ret.selected = 0;
    return ret;
}
