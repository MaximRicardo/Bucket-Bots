#include "tx_hud.h"
#include "tx_tex.h"

struct Tx_HudTexs Tx_HudTexs(void)
{
    struct Tx_HudTexs ret;
    ret.main = Tx_Tex(TX_HUD_TEX_DIR "hud.png");
    return ret;
}

void Tx_HudTexs_deinit(struct Tx_HudTexs *self)
{
    Tx_Tex_deinit(&self->main);
}
