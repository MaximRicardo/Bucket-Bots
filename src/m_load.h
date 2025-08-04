#pragma once

// map loading

#include "m_sector.h"
#include "tx_tex.h"

void M_load(const char *path, struct M_SectorVec *sects,
            struct Tx_TexVec *texs);
