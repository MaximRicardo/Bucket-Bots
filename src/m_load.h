#pragma once

// map loading

#include "m_sector.h"
#include "m_thing.h"
#include "p_player.h"
#include "tx_tex.h"

void M_load(const char *path, struct M_SectorVec *sects, struct Tx_TexVec *texs,
            struct M_ThingVec *things, struct P_Player *player);
