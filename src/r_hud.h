#pragma once

#include "p_player.h"
#include "r_frame.h"
#include "tx_hud.h"

#define R_GUN_SWAY_SPEED 3.f

void R_render_hud(struct R_Frame *frame, const struct Tx_HudTexs *texs,
                  const struct P_Player *player);
