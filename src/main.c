
#include <kernel.h>
#include <sifrpc.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>

#include "game.h"
#include "renderer.h"
#include "memory_budget.h"

static unsigned char pad_buffer[256] __attribute__((aligned(64)));

static int pad_ready = 0;
static int previous_buttons = 0;

static GameInput poll_game_input(void)
{
    GameInput input = {0};
    struct padButtonStatus buttons;

    if (!pad_ready)
        return input;

    int state = padGetState(0, 0);

    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1)
        return input;

    if (padRead(0, 0, &buttons) == 0)
        return input;

    unsigned short pressed = buttons.btns;

    input.left  = !(pressed & PAD_LEFT);
    input.right = !(pressed & PAD_RIGHT);
    input.up    = !(pressed & PAD_UP);
    input.down  = !(pressed & PAD_DOWN);

    input.jump   = !(pressed & PAD_CROSS);
    input.attack = !(pressed & PAD_SQUARE);
    input.dash   = !(pressed & PAD_CIRCLE);

    input.jump_pressed =
        input.jump && !(previous_buttons & PAD_CROSS);

    input.attack_pressed =
        input.attack && !(previous_buttons & PAD_SQUARE);

    input.dash_pressed =
        input.dash && !(previous_buttons & PAD_CIRCLE);

    previous_buttons = pressed;

    return input;
}

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;
    GameState game;

    (void)argc;
    (void)argv;

    SifInitRpc(0);

    /* Inicializar gráficos primero. */
    gs = gsKit_init_global();

    if (!gs)
    {
        SleepThread();
        return 1;
    }

    gs->PrimAlphaEnable = GS_SETTING_ON;

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_RELE_OFF,
                D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
                D_CTRL_STD_OFF, D_CTRL_RCYC_8,
                1 << DMA_CHANNEL_GIF);

    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    /* Inicializar el juego. */
    game_init(&game);

    /* El mando es opcional: si falla, el juego igual se muestra. */
    if (padInit(0) >= 1)
    {
        if (padPortOpen(0, 0, pad_buffer) != 0)
            pad_ready = 1;
        else
            padEnd();
    }

    /* Bucle principal. */
    for (;;)
    {
        GameInput input = poll_game_input();

        game_update(&game, &input);
        game_render(gs, &game);

        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
