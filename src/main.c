#include <kernel.h>
#include <sifrpc.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>

#include <stdint.h>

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
        /* Do not retain stale edge-detection state across disconnects. */
        previous_buttons = 0;
        return input;
    }

    if (padRead(0, 0, &buttons) == 0) {
        previous_buttons = 0;
        return input;
    }

    /* PS2 libpad reports a pressed button as a cleared bit. */
    held = (uint16_t)(~buttons.btns);

    /* Movement is continuous while the direction is held. */
    input.left = (held & PAD_LEFT) != 0;
    input.right = (held & PAD_RIGHT) != 0;

    /* Actions trigger once on the transition from released to pressed. */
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
    int pad_initialized;

    (void)argc;
    (void)argv;

    /* Initialize the PS2 RPC layer before using gsKit or libpad. */
    SifInitRpc(0);

    /* Initialize video first so a missing controller cannot prevent output. */
    gs = gsKit_init_global();
    if (gs == NULL)
        return 1;

    /*
     * Match the documented gsKit setup used by its PS2 examples.
     * The prototype is 2D-only, so explicitly disable the Z buffer.
     */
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

    /* Controller input is optional; graphics and gameplay still run without it. */
    pad_initialized = padInit(0);
    if (pad_initialized == 1) {
        pad_ready = (padPortOpen(0, 0, pad_buffer) != 0);
    }

    for (;;) {
        GameInput input = poll_game_input();

        if (game.room_index < 0 || game.room_index >= GAME_ROOM_COUNT)
            game_init(&game);

        game_update(&game, &input);
        game_render(gs, &game);

        /*
         * Submit the queued GIF/DMA work first, then wait for the display
         * flip. This is the order used by the upstream gsKit one-shot
         * examples; flipping before queue_exec can leave the frame queue
         * unsent and make OPL appear to return to its menu.
         */
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
