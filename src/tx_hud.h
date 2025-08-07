#pragma once

#include "tx_tex.h"

#define TX_HUD_TEX_DIR "../resources/"

struct Tx_HudTexs {

    struct Tx_Tex main;
};

struct Tx_HudTexs Tx_HudTexs(void);
void Tx_HudTexs_deinit(struct Tx_HudTexs *self);
