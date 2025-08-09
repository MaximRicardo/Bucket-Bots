#include "p_input.h"
#include <raylib.h>

int pkey_to_raykey(enum P_Key key)
{
    switch (key) {

    case P_KEY_W:
        return KEY_W;

    case P_KEY_A:
        return KEY_A;

    case P_KEY_S:
        return KEY_S;

    case P_KEY_D:
        return KEY_D;

    case P_KEY_LEFT:
        return KEY_LEFT;

    case P_KEY_RIGHT:
        return KEY_RIGHT;

    case P_KEY_E:
        return KEY_E;

    case P_KEY_R:
        return KEY_R;

    case P_KEY_F:
        return KEY_F;

    case P_KEY_SPACE:
        return KEY_SPACE;

    case P_KEY_ONE:
        return KEY_ONE;

    case P_KEY_TWO:
        return KEY_TWO;
    }
}

bool P_key_down(enum P_Key key)
{
    return IsKeyDown(pkey_to_raykey(key));
}

bool P_key_pressed(enum P_Key key)
{
    return IsKeyPressed(pkey_to_raykey(key));
}
