#include "tx_load.h"
#include "tx_tex.h"

struct Tx_TexVec Tx_load_things(void)
{
    struct Tx_TexVec texs = Tx_TexVec();

    Tx_TexVec_push_back(&texs, Tx_Tex(TX_THING_TEX_DIR "bucket.png"));

    return texs;
}
