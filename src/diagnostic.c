#include <gsKit.h>
#include <dmaKit.h>

/*
 * Minimal GS-only diagnostic.
 *
 * This deliberately draws no sprites, text, textures, controller input,
 * or game state. It tests only gsKit initialization, framebuffer setup,
 * GIF DMA submission, and buffer flipping.
 */
int main(int argc, char *argv[])
{
    GSGLOBAL *gs;
    unsigned int frame = 0;
    unsigned int phase = 0;
    static const unsigned char colors[6][3] = {
        {32, 32, 32},
        {220, 48, 48},
        {48, 200, 80},
        {48, 96, 220},
        {220, 190, 48},
        {180, 64, 200}
    };

    (void)argc;
    (void)argv;

    /* Keep the historical graphics-first path: no IOP reset or RPC init. */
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
        if ((frame++ % 60u) == 0u)
            phase = (phase + 1u) % 6u;

        gsKit_clear(gs, GS_SETREG_RGBAQ(
            colors[phase][0], colors[phase][1], colors[phase][2], 0x80, 0
        ));
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
