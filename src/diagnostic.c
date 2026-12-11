#include <sifrpc.h>
#include "ps2_startup.h"
#include <gsKit.h>
#include <dmaKit.h>

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;

    (void)argc;
    (void)argv;

    /* Keep the same low-level graphics startup as the game, but do not
       initialize the game state, renderer, or controller. */
    hkps2_prepare_iop();

    gs = gsKit_init_global();
    if (gs == 0)
        return 1;

    gs->PSM = GS_PSM_CT24;
    gs->PSMZ = GS_PSMZ_16S;
    gs->ZBuffering = GS_SETTING_OFF;
    gs->PrimAlphaEnable = GS_SETTING_ON;

    dmaKit_init(
        D_CTRL_RELE_OFF,
        D_CTRL_MFD_OFF,
        D_CTRL_STS_UNSPEC,
        D_CTRL_STD_OFF,
        D_CTRL_RCYC_8,
        1 << DMA_CHANNEL_GIF
    );
    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);
    gsKit_set_primalpha(gs, GS_BLEND_BACK2FRONT, 0);
    gsKit_set_test(gs, GS_ZTEST_OFF);

    for (;;) {
        gsKit_clear(gs, GS_SETREG_RGBAQ(8, 14, 24, 0x80, 0));

        /* Three large, unmistakable color blocks: the test passes only
           if the PS2 remains in this loop and keeps presenting frames. */
        gsKit_prim_sprite(gs, 72.0f, 96.0f, 216.0f, 352.0f, 1,
                          GS_SETREG_RGBAQ(220, 55, 65, 0x80, 0));
        gsKit_prim_sprite(gs, 248.0f, 96.0f, 392.0f, 352.0f, 1,
                          GS_SETREG_RGBAQ(70, 205, 125, 0x80, 0));
        gsKit_prim_sprite(gs, 424.0f, 96.0f, 568.0f, 352.0f, 1,
                          GS_SETREG_RGBAQ(75, 125, 225, 0x80, 0));

        /* Submit this frame to the GS before waiting for the display flip. */
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
