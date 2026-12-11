
#include <kernel.h>
#include <gsKit.h>
#include <dmaKit.h>

static void draw_rect(GSGLOBAL *gs,
                      float x1, float y1,
                      float x2, float y2,
                      u64 color)
{
    gsKit_prim_sprite(gs, x1, y1, x2, y2, 1, color);
}

static unsigned char glyph(char c, int row)
{
    static const unsigned char letters[7][7] = {
        {17, 17, 31, 17, 17, 17, 17}, /* H */
        {17, 18, 20, 24, 20, 18, 17}, /* K */
        {30, 17, 17, 30, 16, 16, 16}, /* P */
        {15, 16, 16, 14, 1, 1, 30},   /* S */
        {31, 4, 4, 4, 4, 4, 4},       /* T */
        {31, 16, 16, 30, 16, 16, 31}, /* E */
        {14, 17, 1, 2, 4, 8, 31}      /* 2 */
    };

    int index = -1;

    switch (c) {
        case 'H': index = 0; break;
        case 'K': index = 1; break;
        case 'P': index = 2; break;
        case 'S': index = 3; break;
        case 'T': index = 4; break;
        case 'E': index = 5; break;
        case '2': index = 6; break;
        default: return 0;
    }

    return letters[index][row];
}

static void draw_text(GSGLOBAL *gs, const char *text,
                      float x, float y, float scale, u64 color)
{
    int i, row, col;

    for (i = 0; text[i] != '\0'; i++) {
        for (row = 0; row < 7; row++) {
            unsigned char bits = glyph(text[i], row);

            for (col = 0; col < 5; col++) {
                if (bits & (1 << (4 - col))) {
                    draw_rect(gs,
                        x + i * 6 * scale + col * scale,
                        y + row * scale,
                        x + i * 6 * scale + (col + 1) * scale,
                        y + (row + 1) * scale,
                        color);
                }
            }
        }
    }
}

int main(int argc, char *argv[])
{
    GSGLOBAL *gs;

    (void)argc;
    (void)argv;

    gs = gsKit_init_global();

    if (!gs)
        SleepThread();

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF,
                D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF,
                D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);

    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    for (;;) {
        gsKit_clear(gs, GS_SETREG_RGBAQ(0, 0, 0, 0x80, 0));

        draw_text(gs, "HKPS2 TEST", 180, 100, 5,
                  GS_SETREG_RGBAQ(255, 255, 255, 0x80, 0));

        draw_rect(gs, 180, 190, 280, 290,
                  GS_SETREG_RGBAQ(255, 0, 0, 0x80, 0));

        draw_rect(gs, 290, 190, 390, 290,
                  GS_SETREG_RGBAQ(0, 255, 0, 0x80, 0));

        draw_rect(gs, 400, 190, 500, 290,
                  GS_SETREG_RGBAQ(0, 0, 255, 0x80, 0));

        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
    }

    return 0;
}
