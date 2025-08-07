#pragma once

#include "m_thing.h"
#include "p_player.h"
#include "r_bsp.h"
#include "r_frame.h"
#include "tx_hud.h"
#include "tx_tex.h"

void R_render_world(const struct P_Player *player, struct R_Frame *frame,
                    const struct Tx_TexVec *texs,
                    const struct Tx_TexVec *thing_texs,
                    const struct Tx_HudTexs *hud, const struct R_BSP *bsp,
                    const struct M_ThingVec *things);
