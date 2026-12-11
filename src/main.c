
#include <kernel.h>
#include <gsKit.h>
#include <dmaKit.h>

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;

    (void)argc;
    (void)argv;

    gs = gsKit_init_global();

    if (!gs)
        return 1;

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

    while (1)
    {
        gsKit_clear(
            gs,
            GS_SETREG_RGBAQ(20, 80, 180, 0x80, 0x00)
        );

        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
