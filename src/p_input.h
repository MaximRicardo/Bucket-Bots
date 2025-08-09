#pragma once

#include <stdbool.h>

enum P_Key {

    P_KEY_W,
    P_KEY_A,
    P_KEY_S,
    P_KEY_D,

    P_KEY_LEFT,
    P_KEY_RIGHT,

    P_KEY_E,
    P_KEY_R,
    P_KEY_F,
    P_KEY_SPACE,

    P_KEY_ONE,
    P_KEY_TWO,
};

bool P_key_down(enum P_Key key);
bool P_key_pressed(enum P_Key key);
