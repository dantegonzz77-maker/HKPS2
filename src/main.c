#include <kernel.h>
#include <sifrpc.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>

#include "game.h"
#include "renderer.h"
#include "memory_budget.h"

static unsigned char pad_buffer[256] __attribute__((aligned(64)));

static GameInput poll_game_input(int *previous_buttons)
{
    GameInput input = {0, 0, 0, 0, 0, 0, 0, 0};
    struct padButtonStatus buttons;
    int state = padGetState(0, 0);

    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1)
        return input;

    if (padRead(0, 0, &buttons) > 0) {
        int held = (int)(0xffffu ^ (unsigned int)buttons.btns);
        int pressed = held & ~(*previous_buttons);
        input.left = (held & PAD_LEFT) != 0;
        input.right = (held & PAD_RIGHT) != 0;
        input.jump_pressed = (pressed & PAD_CROSS) != 0;
        input.slash_pressed = (pressed & PAD_SQUARE) != 0;
        input.pause_pressed = (pressed & PAD_START) != 0;
        input.dash_pressed = (pressed & PAD_R1) != 0;
        input.heal_pressed = (pressed & PAD_L1) != 0;
        input.map_pressed = (pressed & PAD_SELECT) != 0;
        *previous_buttons = held;
    }
    return input;
}

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;
    GameState game;
    int previous_buttons = 0;
    (void)argc;
    (void)argv;

    SifInitRpc(0);
    if (padInit(0) < 1) {
        SleepThread();
        return 1;
    }
    if (padPortOpen(0, 0, pad_buffer) == 0) {
        padEnd();
        SleepThread();
        return 1;
    }

    gs = gsKit_init_global();
    if (!gs) {
        padPortClose(0, 0);
        padEnd();
        SleepThread();
        return 1;
    }

    gs->PrimAlphaEnable = GS_SETTING_ON;
    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
                D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);
    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);
    game_init(&game);

    for (;;) {
        GameInput input = poll_game_input(&previous_buttons);
        game_update(&game, &input);
        game_render(gs, &game);
        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
