#pragma once

#include "tx_tex.h"
#include <stdint.h>

#define TX_THING_TEX_DIR "../resources/"

// raylib already uses stb image so we gotta do this fuckery
uint8_t *Tx_stbi_load(const char *path, int *x, int *y, int *comp,
                      int req_comp);
struct Tx_TexVec Tx_load_things(void);
