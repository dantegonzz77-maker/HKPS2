
#include "renderer.h"

#define C(r, g, b) GS_SETREG_RGBAQ((r), (g), (b), 0x80, 0x00)

static void quad(GSGLOBAL *gs, float x, float y, float w, float h, u64 color);

/* Tiny 3x5 uppercase font: 36 glyphs, 180 bytes, no texture allocation. */
static const unsigned char font3x5[36][5] = {
    {7,5,7,5,5}, {6,5,6,5,6}, {7,4,4,4,7}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {7,4,5,5,7}, {5,5,7,5,5}, {7,2,2,2,7}, {3,1,1,5,7},
    {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5}, {5,7,7,7,5}, {7,5,5,5,7},
    {6,5,6,4,4}, {7,5,7,1,1}, {6,5,6,5,5}, {7,4,7,1,7}, {7,2,2,2,2},
    {5,5,5,5,7}, {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7},
    {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1},
    {7,4,7,1,7}, {7,4,7,5,7}, {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}
};

static void draw_text(GSGLOBAL *gs, float x, float y, float scale,
                      const char *text, u64 color)
{
    while (*text) {
        unsigned int index;
        int row, col;
        char ch = *text++;

        if (ch == ' ') {
            x += 4.0f * scale;
            continue;
        }

        if (ch >= 'A' && ch <= 'Z')
            index = (unsigned int)(ch - 'A');
        else if (ch >= '0' && ch <= '9')
            index = 26u + (unsigned int)(ch - '0');
        else {
            x += 4.0f * scale;
            continue;
        }

        for (row = 0; row < 5; ++row) {
            for (col = 0; col < 3; ++col) {
                if (font3x5[index][row] & (1u << (2 - col)))
                    quad(gs, x + (float)col * scale,
                         y + (float)row * scale,
                         scale, scale, color);
            }
        }

        x += 4.0f * scale;
    }
}

/* CAMBIO: usamos prim_sprite, que ya funcionó en la prueba de PS2. */
static void quad(GSGLOBAL *gs, float x, float y, float w, float h, u64 color)
{
    gsKit_prim_sprite(gs, x, y, x + w, y + h, 1, color);
}

static float sx(const GSGLOBAL *gs)
{
    return (float)gs->Width / 640.0f;
}

static float sy(const GSGLOBAL *gs)
{
    return (float)gs->Height / 448.0f;
}

static void draw_wayfarer(GSGLOBAL *gs, const GameState *game)
{
    float x = game->player_x;
    float y = game->player_y;
    float scale_x = sx(gs), scale_y = sy(gs);
    float facing = (float)game->player_facing;
    u64 cloak = C(19, 27, 37);
    u64 hood = C(92, 112, 119);
    u64 trim = C(167, 185, 173);
    u64 lantern = C(229, 181, 102);

    quad(gs, (x + 3.0f) * scale_x, (y + 25.0f) * scale_y,
         22.0f * scale_x, 20.0f * scale_y, cloak);

    gsKit_prim_triangle(gs,
        (x + 2.0f) * scale_x, (y + 35.0f) * scale_y,
        (x + 12.0f) * scale_x, (y + 45.0f) * scale_y,
        (x + 7.0f) * scale_x, (y + 28.0f) * scale_y,
        1, C(39, 53, 66));

    gsKit_prim_triangle(gs,
        (x + 18.0f) * scale_x, (y + 28.0f) * scale_y,
        (x + 27.0f) * scale_x, (y + 44.0f) * scale_y,
        (x + 24.0f) * scale_x, (y + 34.0f) * scale_y,
        1, C(39, 53, 66));

    quad(gs, (x + 5.0f) * scale_x, (y + 7.0f) * scale_y,
         20.0f * scale_x, 23.0f * scale_y, hood);

    gsKit_prim_triangle(gs,
        (x + 5.0f) * scale_x, (y + 12.0f) * scale_y,
        (x + 10.0f) * scale_x, (y - 1.0f) * scale_y,
        (x + 15.0f) * scale_x, (y + 9.0f) * scale_y,
        1, trim);

    quad(gs, (x + 12.0f) * scale_x, (y + 16.0f) * scale_y,
         8.0f * scale_x, 8.0f * scale_y, C(18, 26, 34));

    quad(gs, (x + 15.0f) * scale_x, (y + 18.0f) * scale_y,
         4.0f * scale_x, 4.0f * scale_y, lantern);

    quad(gs, (x + (facing > 0.0f ? 22.0f : 1.0f)) * scale_x,
         (y + 30.0f) * scale_y, 5.0f * scale_x,
         8.0f * scale_y, trim);

    if (game->slash_frames > 0) {
        float sx0 = (facing > 0.0f ? x + 25.0f : x - 42.0f) * scale_x;
        float sx1 = (facing > 0.0f ? x + 69.0f : x + 2.0f) * scale_x;

        gsKit_prim_line(gs, sx0, (y + 24.0f) * scale_y,
                        sx1, (y + 9.0f) * scale_y,
                        4, C(224, 232, 218));

        gsKit_prim_line(gs, sx0, (y + 25.0f) * scale_y,
                        sx1, (y + 37.0f) * scale_y,
                        2, C(169, 198, 184));
    }
}

static void draw_enemy(GSGLOBAL *gs, const GameState *game,
                       const GameRoomDefinition *room)
{
    float x;
    float y = room->is_boss ? 320.0f : 367.0f;
    float scale_x = sx(gs), scale_y = sy(gs);
    const GameEnemy *enemy = &game->enemies[game->room_index];

    x = enemy->x;

    if (enemy->hp == 0) {
        quad(gs, x * scale_x, 403.0f * scale_y,
             (room->is_boss ? 62.0f : 28.0f) * scale_x,
             7.0f * scale_y, C(48, 47, 57));
        return;
    }

    if (room->is_boss) {
        quad(gs, (x - 30.0f) * scale_x, (y + 29.0f) * scale_y,
             64.0f * scale_x, 48.0f * scale_y, C(54, 48, 70));

        quad(gs, (x - 24.0f) * scale_x, (y + 8.0f) * scale_y,
             52.0f * scale_x, 39.0f * scale_y, C(104, 80, 123));

        gsKit_prim_triangle(gs,
            (x - 22.0f) * scale_x, (y + 16.0f) * scale_y,
            (x - 12.0f) * scale_x, (y - 7.0f) * scale_y,
            (x + 1.0f) * scale_x, (y + 15.0f) * scale_y,
            1, C(157, 132, 167));

        gsKit_prim_triangle(gs,
            (x + 5.0f) * scale_x, (y + 15.0f) * scale_y,
            (x + 25.0f) * scale_x, (y - 5.0f) * scale_y,
            (x + 25.0f) * scale_x, (y + 24.0f) * scale_y,
            1, C(157, 132, 167));

        quad(gs, (x - 13.0f) * scale_x, (y + 23.0f) * scale_y,
             7.0f * scale_x, 6.0f * scale_y, C(240, 186, 111));

        quad(gs, (x + 8.0f) * scale_x, (y + 23.0f) * scale_y,
             7.0f * scale_x, 6.0f * scale_y, C(240, 186, 111));
    } else {
        quad(gs, (x - 13.0f) * scale_x, (y + 12.0f) * scale_y,
             29.0f * scale_x, 31.0f * scale_y, C(58, 66, 74));

        quad(gs, (x - 9.0f) * scale_x, (y + 2.0f) * scale_y,
             21.0f * scale_x, 19.0f * scale_y, C(119, 137, 137));

        quad(gs, (x - 5.0f) * scale_x, (y + 10.0f) * scale_y,
             3.0f * scale_x, 4.0f * scale_y, C(236, 194, 123));

        quad(gs, (x + 5.0f) * scale_x, (y + 10.0f) * scale_y,
             3.0f * scale_x, 4.0f * scale_y, C(236, 194, 123));
    }
}

static void draw_room_backdrop(GSGLOBAL *gs, const GameRoomDefinition *room,
                               int room_index)
{
    float scale_x = sx(gs), scale_y = sy(gs);
    u64 bg = C(8, 13, 20);
    u64 far = C(20, 31, 39);
    u64 stone = C(45, 57, 65);
    u64 accent = C(102, 137, 123);
    int i;

    switch (room->theme) {
    case ROOM_THEME_CRYSTAL:
        bg = C(7, 16, 29); far = C(16, 42, 62);
        stone = C(42, 85, 105); accent = C(117, 205, 225);
        break;
    case ROOM_THEME_ASH:
        bg = C(21, 12, 15); far = C(52, 30, 28);
        stone = C(87, 54, 48); accent = C(208, 117, 76);
        break;
    case ROOM_THEME_GARDEN:
        bg = C(5, 21, 24); far = C(12, 51, 52);
        stone = C(34, 88, 76); accent = C(116, 184, 134);
        break;
    case ROOM_THEME_TOWER:
        bg = C(16, 15, 27); far = C(43, 39, 64);
        stone = C(69, 68, 91); accent = C(182, 159, 120);
        break;
    case ROOM_THEME_ABYSS:
        bg = C(5, 6, 15); far = C(18, 17, 39);
        stone = C(45, 40, 75); accent = C(155, 125, 198);
        break;
    case ROOM_THEME_FROST:
        bg = C(9, 20, 30); far = C(27, 55, 70);
        stone = C(75, 105, 121); accent = C(173, 220, 230);
        break;
    case ROOM_THEME_FORGE:
        bg = C(23, 11, 8); far = C(61, 27, 19);
        stone = C(104, 57, 39); accent = C(234, 132, 69);
        break;
    default:
        break;
    }

    gsKit_clear(gs, bg);
    gsKit_set_test(gs, GS_ZTEST_OFF);

    quad(gs, 0.0f, 0.0f, 640.0f * scale_x,
         74.0f * scale_y, C(4, 7, 13));

    for (i = 0; i < 5; ++i) {
        float x = (float)(i * 142 - 28) * scale_x;
        float h = (float)(118 + ((i + room_index) % 3) * 35) * scale_y;

        quad(gs, x, (270.0f * scale_y) - h,
             76.0f * scale_x, h, far);

        quad(gs, x + 21.0f * scale_x, (320.0f * scale_y) - h,
             13.0f * scale_x, h * 0.62f, stone);
    }

    for (i = 0; i < 7; ++i) {
        float px = (float)(62 + i * 83) * scale_x;
        float py = (float)(122 + ((i * 13 + room_index * 17) % 80)) * scale_y;

        if (room->theme == ROOM_THEME_CRYSTAL) {
            gsKit_prim_triangle(gs, px, py - 15.0f * scale_y,
                px - 8.0f * scale_x, py + 8.0f * scale_y,
                px + 7.0f * scale_x, py + 8.0f * scale_y,
                1, accent);
        } else if (room->theme == ROOM_THEME_GARDEN ||
                   room->theme == ROOM_THEME_MOSS) {
            gsKit_prim_line(gs, px, py + 16.0f * scale_y,
                            px + 9.0f * scale_x, py - 8.0f * scale_y,
                            2, accent);

            quad(gs, px - 4.0f * scale_x, py + 4.0f * scale_y,
                 9.0f * scale_x, 4.0f * scale_y, accent);
        } else if (room->theme == ROOM_THEME_TOWER) {
            quad(gs, px, py, 6.0f * scale_x,
                 27.0f * scale_y, accent);

            quad(gs, px - 5.0f * scale_x, py + 5.0f * scale_y,
                 16.0f * scale_x, 4.0f * scale_y, accent);
        } else {
            quad(gs, px, py, 3.0f * scale_x,
                 3.0f * scale_y, accent);
        }
    }

    quad(gs, 25.0f * scale_x, 70.0f * scale_y,
         20.0f * scale_x, 294.0f * scale_y, stone);

    quad(gs, 590.0f * scale_x, 56.0f * scale_y,
         22.0f * scale_x, 308.0f * scale_y, stone);
}

void game_render(GSGLOBAL *gs, const GameState *game)
{
    const GameRoomDefinition *room;

    /* Keep a bad state from indexing outside the static room table. */
    if (gs == NULL || game == NULL) return;
    if (game->room_index < 0 || game->room_index >= GAME_ROOM_COUNT) return;
    room = &game_rooms[game->room_index];
    float scale_x = sx(gs), scale_y = sy(gs);
    u64 floor = C(54, 67, 75);
    u64 line = C(111, 130, 132);
    int i;

    draw_room_backdrop(gs, room, game->room_index);

    quad(gs, 0.0f, 410.0f * scale_y,
         640.0f * scale_x, 38.0f * scale_y, floor);

    quad(gs, 0.0f, 407.0f * scale_y,
         640.0f * scale_x, 3.0f * scale_y, line);

    for (i = 0; i < GAME_PLATFORM_MAX; ++i) {
        const GamePlatform *platform = &room->platforms[i];

        if (platform->width > 0.0f) {
            quad(gs, platform->x * scale_x, platform->y * scale_y,
                 platform->width * scale_x, 12.0f * scale_y, floor);

            quad(gs, platform->x * scale_x,
                 (platform->y - 3.0f) * scale_y,
                 platform->width * scale_x, 3.0f * scale_y, line);
        }
    }

    if (room->hazard_width > 0.0f) {
        int count = (int)(room->hazard_width / 12.0f);

        for (i = 0; i < count; ++i) {
            float px = (room->hazard_x + (float)i * 12.0f) * scale_x;

            gsKit_prim_triangle(gs, px, 397.0f * scale_y,
                px + 6.0f * scale_x, 408.0f * scale_y,
                px + 12.0f * scale_x, 397.0f * scale_y,
                1, C(199, 112, 77));
        }
    }

    if (game->room_index > 0)
        quad(gs, 0.0f, 345.0f * scale_y,
             25.0f * scale_x, 65.0f * scale_y, C(40, 58, 69));

    if (game->room_index < GAME_ROOM_COUNT - 1)
        quad(gs, 615.0f * scale_x, 345.0f * scale_y,
             25.0f * scale_x, 65.0f * scale_y, C(40, 58, 69));

    draw_enemy(gs, game, room);

    if (!game->geo_collected[game->room_index]) {
        float gx = room->geo_x * scale_x;
        float gy = 365.0f * scale_y;

        gsKit_prim_triangle(gs, gx, gy - 8.0f * scale_y,
            gx - 7.0f * scale_x, gy,
            gx, gy + 8.0f * scale_y, 1, C(106, 199, 213));

        gsKit_prim_triangle(gs, gx, gy - 8.0f * scale_y,
            gx + 7.0f * scale_x, gy,
            gx, gy + 8.0f * scale_y, 1, C(174, 229, 216));
    }

    if (room->ability_reward != 0u &&
        !game->ability_collected[game->room_index]) {
        float rx = room->relic_x * scale_x;
        float ry = room->relic_y * scale_y;

        gsKit_prim_triangle(gs, rx, ry - 12.0f * scale_y,
            rx - 9.0f * scale_x, ry,
            rx, ry + 12.0f * scale_y, 1, C(196, 167, 111));

        gsKit_prim_triangle(gs, rx, ry - 12.0f * scale_y,
            rx + 9.0f * scale_x, ry,
            rx, ry + 12.0f * scale_y, 1, C(227, 215, 163));

        quad(gs, rx - 2.0f * scale_x, ry - 4.0f * scale_y,
             4.0f * scale_x, 8.0f * scale_y, C(245, 237, 194));
    }

    draw_wayfarer(gs, game);

    for (i = 0; i < 5; ++i) {
        u64 hp_color = i < game->player_hp ?
            C(224, 231, 217) : C(55, 62, 77);

        quad(gs, (22.0f + (float)i * 18.0f) * scale_x,
             22.0f * scale_y, 12.0f * scale_x,
             12.0f * scale_y, hp_color);
    }

    for (i = 0; i < 10; ++i) {
        u64 soul_color = i < game->soul ?
            C(121, 188, 207) : C(37, 52, 68);

        quad(gs, (22.0f + (float)i * 10.0f) * scale_x,
             42.0f * scale_y, 7.0f * scale_x,
             5.0f * scale_y, soul_color);
    }

    for (i = 0; i < GAME_ROOM_COUNT; ++i) {
        u64 room_color = i == game->room_index ?
            C(196, 218, 199) : C(48, 61, 77);

        quad(gs, (526.0f + (float)i * 16.0f) * scale_x,
             22.0f * scale_y, 10.0f * scale_x,
             6.0f * scale_y, room_color);
    }

    for (i = 0; i < (int)(game->geo > 24u ? 24u : game->geo); ++i) {
        quad(gs, (22.0f + (float)i * 4.0f) * scale_x,
             54.0f * scale_y, 2.0f * scale_x,
             4.0f * scale_y, C(190, 153, 79));
    }

    if (room->is_boss && game->enemies[game->room_index].hp > 0) {
        int total = (int)room->enemy_hp;
        int remaining = (int)game->enemies[game->room_index].hp;

        quad(gs, 205.0f * scale_x, 26.0f * scale_y,
             230.0f * scale_x, 8.0f * scale_y, C(53, 42, 66));

        quad(gs, 207.0f * scale_x, 28.0f * scale_y,
             226.0f * (float)remaining / (float)total * scale_x,
             4.0f * scale_y, C(190, 125, 177));
    }

    {
        static const char *room_names[GAME_ROOM_COUNT] = {
            "MOSSWAY", "PRISM GROTTO", "CINDER", "DROWNED",
            "BELFRY", "FROSTGLASS", "EMBER", "QUIET CHASM"
        };

        draw_text(gs, 526.0f * scale_x, 39.0f * scale_y,
                  1.35f * scale_x, room_names[game->room_index],
                  C(183, 199, 190));

        draw_text(gs, 22.0f * scale_x, 67.0f * scale_y,
                  1.0f * scale_x,
                  "CROSS JUMP SQUARE SLASH R1 DASH",
                  C(104, 125, 139));

        if (game->abilities & GAME_ABILITY_DOUBLE_JUMP)
            draw_text(gs, 22.0f * scale_x, 78.0f * scale_y,
                      1.0f * scale_x, "DOUBLE JUMP",
                      C(124, 194, 213));

        if (game->abilities & GAME_ABILITY_FOCUS)
            draw_text(gs, 22.0f * scale_x, 89.0f * scale_y,
                      1.0f * scale_x, "L1 FOCUS",
                      C(183, 168, 213));
    }

    if (game->map_visible) {
        static const float map_x[GAME_ROOM_COUNT] =
            {190.0f, 292.0f, 394.0f, 496.0f, 496.0f, 394.0f, 292.0f, 190.0f};

        static const float map_y[GAME_ROOM_COUNT] =
            {220.0f, 178.0f, 220.0f, 178.0f, 280.0f, 322.0f, 280.0f, 322.0f};

        quad(gs, 0.0f, 0.0f, 640.0f * scale_x,
             448.0f * scale_y,
             GS_SETREG_RGBAQ(3, 7, 15, 0x78, 0));

        draw_text(gs, 258.0f * scale_x, 78.0f * scale_y,
                  2.0f * scale_x, "WORLD MAP",
                  C(213, 222, 215));

        for (i = 0; i < GAME_ROOM_COUNT - 1; ++i) {
            gsKit_prim_line(gs,
                map_x[i] * scale_x, map_y[i] * scale_y,
                map_x[i + 1] * scale_x, map_y[i + 1] * scale_y,
                3, C(83, 109, 121));
        }

        for (i = 0; i < GAME_ROOM_COUNT; ++i) {
            u64 node = i == game->room_index ?
                C(219, 194, 127) :
                (i <= game->checkpoint_room ?
                 C(133, 180, 164) : C(63, 78, 96));

            quad(gs, (map_x[i] - 13.0f) * scale_x,
                 (map_y[i] - 10.0f) * scale_y,
                 26.0f * scale_x, 20.0f * scale_y, node);

            quad(gs, (map_x[i] - 4.0f) * scale_x,
                 (map_y[i] - 3.0f) * scale_y,
                 8.0f * scale_x, 6.0f * scale_y, C(13, 22, 30));
        }

        draw_text(gs, 246.0f * scale_x, 374.0f * scale_y,
                  1.5f * scale_x, "SELECT CLOSE",
                  C(177, 191, 199));
    }

    if (game->paused || game->game_complete) {
        quad(gs, 105.0f * scale_x, 164.0f * scale_y,
             430.0f * scale_x, 112.0f * scale_y,
             GS_SETREG_RGBAQ(5, 9, 18, 0x70, 0));

        draw_text(gs, 280.0f * scale_x, 187.0f * scale_y,
                  2.0f * scale_x,
                  game->game_complete ? "THE END" : "PAUSED",
                  game->game_complete ?
                  C(223, 202, 143) : C(211, 225, 231));

        quad(gs, 174.0f * scale_x, 207.0f * scale_y,
             292.0f * scale_x, 5.0f * scale_y,
             game->game_complete ?
             C(197, 185, 125) : C(215, 225, 231));

        if (game->game_complete) {
            quad(gs, 293.0f * scale_x, 187.0f * scale_y,
                 54.0f * scale_x, 5.0f * scale_y,
                 C(197, 185, 125));
        }
    }
}
