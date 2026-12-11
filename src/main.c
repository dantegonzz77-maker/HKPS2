#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>

#include <stdint.h>

#include "ps2_startup.h"
#include "game.h"
#include "renderer.h"

static unsigned char pad_buffer[256]
    __attribute__((aligned(64)));

static int pad_ready = 0;
static uint16_t previous_buttons = 0;

static GameInput poll_game_input(void)
{
    GameInput input = {0};
    struct padButtonStatus buttons;
    uint16_t held;
    int state;

    if (!pad_ready)
        return input;

    state = padGetState(0, 0);

    /* Only consume a complete, stable controller report. */
    if (state != PAD_STATE_STABLE) {
        previous_buttons = 0;
        return input;
    }

    if (padRead(0, 0, &buttons) == 0) {
        previous_buttons = 0;
        return input;
    }

    /* PS2 libpad reports a pressed button as a cleared bit. */
    held = (uint16_t)(~buttons.btns);

    input.left = (held & PAD_LEFT) != 0;
    input.right = (held & PAD_RIGHT) != 0;
    input.jump_pressed =
        ((held & PAD_CROSS) != 0) &&
        ((previous_buttons & PAD_CROSS) == 0);
    input.slash_pressed =
        ((held & PAD_SQUARE) != 0) &&
        ((previous_buttons & PAD_SQUARE) == 0);
    input.pause_pressed =
        ((held & PAD_START) != 0) &&
        ((previous_buttons & PAD_START) == 0);
    input.dash_pressed =
        ((held & PAD_R1) != 0) &&
        ((previous_buttons & PAD_R1) == 0);
    input.heal_pressed =
        ((held & PAD_L1) != 0) &&
        ((previous_buttons & PAD_L1) == 0);
    input.map_pressed =
        ((held & PAD_SELECT) != 0) &&
        ((previous_buttons & PAD_SELECT) == 0);

    previous_buttons = held;
    return input;
}

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;
    GameState game;

    (void)argc;
    (void)argv;

    /* Start from the standard ROM IOP state left by a standalone launch. */
    hkps2_prepare_iop();

    /* Initialize video first so a missing controller cannot prevent output. */
    gs = gsKit_init_global();
    if (gs == NULL)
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

    game_init(&game);

    /* Load pad support after video is live; failure must not block rendering. */
    if (SifLoadModule("rom0:SIO2MAN", 0, NULL) >= 0 &&
        SifLoadModule("rom0:PADMAN", 0, NULL) >= 0 &&
        padInit(0) == 1) {
        pad_ready = (padPortOpen(0, 0, pad_buffer) != 0);
    }

    for (;;) {
        GameInput input = poll_game_input();

        if (game.room_index < 0 || game.room_index >= GAME_ROOM_COUNT)
            game_init(&game);

        game_update(&game, &input);
        game_render(gs, &game);

        /* Match the gsKit one-shot example frame lifecycle. */
        /* Submit this frame to the GS before waiting for the display flip. */
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
