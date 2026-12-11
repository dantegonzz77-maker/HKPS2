#include "game.h"
#include "memory_budget.h"
#include <assert.h>
#include <stdio.h>

static GameInput no_input(void)
{
    GameInput input = {0, 0, 0, 0, 0, 0, 0, 0};
    return input;
}

int main(void)
{
    GameState game;
    GameInput input;
    float start_x;
    int i;

    assert(HK_BUDGET_RESERVED_TOTAL <= HK_EE_RAM_BYTES);
    assert(HK_BUDGET_FREE_FLOOR == 16u * 1024u * 1024u);
    assert(sizeof(GameState) < 4096u);
    assert(sizeof(game_rooms) < 64u * 1024u);

    /* game_init must clear reserved state as well as active gameplay fields. */
    { unsigned char *bytes = (unsigned char *)&game; size_t n;
      for (n = 0; n < sizeof(game); ++n) bytes[n] = 0xA5u; }
    game_init(&game);
    assert(game.reserved_abilities[0] == 0 && game.reserved_abilities[1] == 0 && game.reserved_abilities[2] == 0);
    assert(game.reserved_state[0] == 0 && game.reserved_state[1] == 0 && game.reserved_state[2] == 0);
    assert(game.player_hp == 5);
    assert(game.enemies[0].hp == 4);
    assert(game.grounded == 1);
    assert(GAME_ROOM_COUNT == 8);
    for (i = 0; i < GAME_ROOM_COUNT; ++i) {
        assert(game.enemies[i].hp == game_rooms[i].enemy_hp);
        int p;
        assert(game_rooms[i].enemy_min < game_rooms[i].enemy_max);
        assert(game_rooms[i].enemy_start >= game_rooms[i].enemy_min);
        assert(game_rooms[i].enemy_start <= game_rooms[i].enemy_max);
        assert(game_rooms[i].geo_x >= 24.0f && game_rooms[i].geo_x <= 616.0f);
        if (game_rooms[i].hazard_width > 0.0f) {
            assert(game_rooms[i].hazard_x >= 24.0f);
            assert(game_rooms[i].hazard_x + game_rooms[i].hazard_width <= 616.0f);
        }
        for (p = 0; p < GAME_PLATFORM_MAX; ++p) {
            const GamePlatform *platform = &game_rooms[i].platforms[p];
            if (platform->width > 0.0f) {
                assert(platform->x >= 24.0f);
                assert(platform->x + platform->width <= 616.0f);
                assert(platform->y > 0.0f && platform->y < 410.0f);
            }
        }
    }

    start_x = game.player_x;
    input = no_input();
    input.right = 1;
    game_update(&game, &input);
    assert(game.player_x > start_x);

    input = no_input();
    input.jump_pressed = 1;
    game_update(&game, &input);
    assert(game.grounded == 0);
    assert(game.velocity_y < 0.0f);

    game.paused = 0;
    game.enemies[0].hp = 4;
    game.player_x = 390.0f;
    game.player_y = 364.0f;
    game.player_facing = 1;
    game.slash_cooldown = 0;
    input = no_input();
    input.slash_pressed = 1;
    game_update(&game, &input);
    assert(game.enemies[0].hp == 3);
    assert(game.soul == 2);

    input = no_input();
    input.pause_pressed = 1;
    game_update(&game, &input);
    assert(game.paused == 1);
    {
        uint32_t frame_before = game.frame_count;
        input = no_input();
        game_update(&game, &input);
        assert(game.frame_count == frame_before);
    }

    /* Contact with a wandering enemy costs one health point. */
    game_init(&game);
    game.player_x = 420.0f;
    game.player_y = 364.0f;
    game.enemies[0].x = 438.0f;
    game.enemies[0].direction = 1;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 0, 0});
    assert(game.player_hp == 4);
    assert(game.hurt_frames > 0);

    /* A forward slash cannot hit an enemy behind the explorer. */
    game_init(&game);
    game.player_x = 500.0f;
    game.player_y = 364.0f;
    game.player_facing = 1;
    input = no_input();
    input.slash_pressed = 1;
    game_update(&game, &input);
    assert(game.enemies[0].hp == 4);

    /* Dash is bounded, travels forward and has a cooldown. */
    game_init(&game);
    input = no_input();
    input.dash_pressed = 1;
    start_x = game.player_x;
    game_update(&game, &input);
    assert(game.player_x > start_x + 5.0f);
    assert(game.dash_cooldown > 0);

    /* Direction + dash on the same frame must dash in the requested direction. */
    game_init(&game);
    input = no_input();
    input.left = 1;
    input.dash_pressed = 1;
    start_x = game.player_x;
    game_update(&game, &input);
    assert(game.player_facing == -1);
    assert(game.player_x < start_x - 5.0f);

    /* Side exits connect the eight original test areas and set checkpoints. */
    game_init(&game);
    game.player_x = 590.0f;
    input = no_input();
    input.right = 1;
    game_update(&game, &input);
    assert(game.room_index == 1);
    assert(game.checkpoint_room == 1);
    assert(game.player_x < 40.0f);

    game.room_index = 4;
    game.player_x = 590.0f;
    game_update(&game, &input);
    assert(game.room_index == 5);
    assert(game.checkpoint_room == 5);

    /* Enemy patrols remain inside every room's declared horizontal bounds. */
    for (i = 0; i < GAME_ROOM_COUNT; ++i) {
        game_init(&game);
        game.room_index = i;
        game.player_x = 200.0f;
        game.player_y = 364.0f;
        game.enemies[i].x = game_rooms[i].enemy_min;
        game.enemies[i].direction = -1;
        input = no_input();
        game_update(&game, &input);
        assert(game.enemies[i].x == game_rooms[i].enemy_min);
        assert(game.enemies[i].direction == 1);

        game.enemies[i].x = game_rooms[i].enemy_max;
        game.enemies[i].direction = 1;
        game_update(&game, &input);
        assert(game.enemies[i].x == game_rooms[i].enemy_max);
        assert(game.enemies[i].direction == -1);
    }

    /* A left exit returns to the previous room and places the player inside it. */
    game_init(&game);
    game.room_index = 1;
    game.checkpoint_room = 1;
    game.player_x = 25.0f;
    input = no_input();
    input.left = 1;
    game_update(&game, &input);
    assert(game.room_index == 0);
    assert(game.checkpoint_room == 0);
    assert(game.player_x > 580.0f);

    /* Each area's Geo cache can be collected only once. */
    game_init(&game);
    game.player_x = 275.0f;
    game.player_y = 364.0f;
    input = no_input();
    game_update(&game, &input);
    assert(game.geo == 5u);
    game_update(&game, &input);
    assert(game.geo == 5u);

    /* Hazard tiles cause damage while grounded. */
    game_init(&game);
    game.room_index = 2;
    game.checkpoint_room = 2;
    game.checkpoint_x = 26.0f;
    game.player_x = 360.0f;
    game.player_y = 364.0f;
    game.contact_cooldown = 0;
    game.hurt_frames = 0;
    game.enemies[2].x = 530.0f;
    game_update(&game, &input);
    assert(game.player_hp == 4);

    /* Losing the last health point restores the latest room checkpoint. */
    game_init(&game);
    game.room_index = 1;
    game.checkpoint_room = 1;
    game.checkpoint_x = 26.0f;
    game.player_x = 345.0f;
    game.player_y = 364.0f;
    game.player_hp = 1;
    game.enemies[1].x = 360.0f;
    input = no_input();
    game_update(&game, &input);
    assert(game.player_hp == 5);
    assert(game.room_index == 1);
    assert(game.player_x == 26.0f);

    /* Focus cannot be used before the relic is unlocked. */
    game_init(&game);
    game.player_hp = 3;
    game.soul = 6;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 1, 0});
    assert(game.player_hp == 3);
    assert(game.soul == 6);

    /* Ability rewards are granted on entering their regions. */
    game_init(&game);
    game_update(&game, &(GameInput){0, 1, 0, 0, 0, 0, 0, 0});
    assert(game.room_index == 1 || game.room_index == 0);
    game.room_index = 1;
    game.player_x = 590.0f;
    game_update(&game, &(GameInput){0, 1, 0, 0, 0, 0, 0, 0});
    assert(game.room_index == 2);
    assert((game.abilities & GAME_ABILITY_DOUBLE_JUMP) == 0);
    game.enemies[2].hp = 0;
    game.player_x = game_rooms[2].relic_x - 14.0f;
    game.player_y = 364.0f;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 0, 0});
    assert((game.abilities & GAME_ABILITY_DOUBLE_JUMP) != 0);
    assert(game.ability_collected[2] == 1);
    game.player_x = 84.0f;
    game.player_y = 300.0f;
    game.grounded = 0;
    game.jumps_used = 1;
    game.velocity_y = 1.0f;
    game_update(&game, &(GameInput){0, 0, 1, 0, 0, 0, 0, 0});
    assert(game.jumps_used == 2);

    /* Falling onto a platform lands on its top surface and recharges jumps. */
    game_init(&game);
    game.player_x = 330.0f;
    game.player_y = 270.0f;
    game.velocity_y = 4.0f;
    game.grounded = 0;
    game.enemies[0].x = 550.0f;
    input = no_input();
    game_update(&game, &input);
    assert(game.grounded == 1);
    assert(game.player_y == 274.0f);
    assert(game.velocity_y == 0.0f);

    /* Landing on the floor or a platform recharges the double jump. */
    game_init(&game);
    game.abilities = GAME_ABILITY_DOUBLE_JUMP;
    game.player_x = 100.0f;
    game.enemies[0].x = 550.0f;
    input = no_input();
    input.jump_pressed = 1;
    game_update(&game, &input);
    assert(game.jumps_used == 1);
    input = no_input();
    game_update(&game, &input);
    input.jump_pressed = 1;
    game_update(&game, &input);
    assert(game.jumps_used == 2);
    input = no_input();
    for (i = 0; i < 90 && !game.grounded; ++i) game_update(&game, &input);
    assert(game.grounded == 1);
    assert(game.jumps_used == 0);
    input.jump_pressed = 1;
    game_update(&game, &input);
    assert(game.jumps_used == 1);

    /* Double jump must reach the Belfry's right platform and collect Focus. */
    game_init(&game);
    game.room_index = 4;
    game.checkpoint_room = 4;
    game.player_x = 520.0f;
    game.abilities = GAME_ABILITY_DOUBLE_JUMP;
    game.enemies[4].x = 90.0f;
    input = no_input();
    input.jump_pressed = 1;
    game_update(&game, &input);
    input = no_input();
    for (i = 0; i < 13; ++i) game_update(&game, &input);
    input.jump_pressed = 1;
    game_update(&game, &input);
    input = no_input();
    for (i = 0; i < 90 && !game.grounded; ++i) game_update(&game, &input);
    assert(game.grounded == 1);
    assert(game.player_y == 276.0f);
    assert((game.abilities & GAME_ABILITY_FOCUS) != 0);
    assert(game.ability_collected[4] == 1);

    /* Focus unlocks only after reaching the Belfry relic on its platform. */
    game_init(&game);
    game.room_index = 3;
    game.player_x = 590.0f;
    game_update(&game, &(GameInput){0, 1, 0, 0, 0, 0, 0, 0});
    assert(game.room_index == 4);
    assert((game.abilities & GAME_ABILITY_FOCUS) == 0);
    game.enemies[4].hp = 0;
    game.player_x = 520.0f;
    game.player_y = 276.0f;
    game.grounded = 1;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 0, 0});
    assert((game.abilities & GAME_ABILITY_FOCUS) != 0);
    assert(game.ability_collected[4] == 1);
    game.player_hp = 3;
    game.soul = 6;
    game.healing_cooldown = 0;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 1, 0});
    assert(game.player_hp == 4);
    assert(game.soul == 3);
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 1, 0});
    assert(game.player_hp == 4); /* healing cooldown prevents repeated use */
    assert(game.soul == 3);

    /* Map overlay toggles without advancing simulation time. */
    game.map_visible = 0;
    {
        uint32_t frame_before = game.frame_count;
        game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 0, 1});
        assert(game.map_visible == 1);
        assert(game.frame_count == frame_before);
    }

    /* Defeating the final guardian completes the prototype campaign. */
    game_init(&game);
    game.room_index = 7;
    game.checkpoint_room = 7;
    game.player_x = 430.0f;
    game.player_y = 364.0f;
    game.player_facing = 1;
    game.enemies[7].x = 480.0f;
    game.enemies[7].hp = 1;
    game.slash_cooldown = 0;
    input = no_input();
    input.slash_pressed = 1;
    game_update(&game, &input);
    assert(game.enemies[7].hp == 0);
    assert(game.game_complete == 1);
    {
        uint32_t frame_before = game.frame_count;
        game_update(&game, &input);
        assert(game.frame_count == frame_before);
    }


    /* Raised platforms above floor spikes must remain safe. */
    game_init(&game);
    game.room_index = 2;
    game.player_x = 410.0f; /* Overlaps the hazard horizontally. */
    game.player_y = 248.0f; /* Standing on the platform at y=294. */
    game.velocity_y = 0.0f;
    game.grounded = 1;
    game.enemies[2].hp = 0;
    input = no_input();
    game_update(&game, &input);
    assert(game.grounded == 1);
    assert(game.player_y + 46.0f < 397.0f);
    assert(game.player_hp == 5);

    /* A dash must also protect against the room's floor hazard. */
    game_init(&game);
    game.room_index = 2;
    game.checkpoint_room = 2;
    game.player_x = 360.0f;
    game.player_y = 364.0f;
    game.enemies[2].x = 550.0f;
    input = no_input();
    input.dash_pressed = 1;
    game_update(&game, &input);
    assert(game.player_hp == 5);

    /* Corrupt room indices must never index beyond the room/enemy arrays. */
    game_init(&game);
    game.room_index = GAME_ROOM_COUNT;
    {
        uint32_t frame_before = game.frame_count;
        game_update(&game, &input);
        assert(game.frame_count == frame_before);
        assert(game.room_index == GAME_ROOM_COUNT);
    }

    /* Enemy contact and slash damage require vertical overlap, not X alone. */
    game_init(&game);
    game.player_x = 420.0f;
    game.player_y = 250.0f;
    game.enemies[0].x = 438.0f;
    game_update(&game, &(GameInput){0, 0, 0, 0, 0, 0, 0, 0});
    assert(game.player_hp == 5);

    game_init(&game);
    game.player_x = 390.0f;
    game.player_y = 250.0f;
    game.player_facing = 1;
    input = no_input();
    input.slash_pressed = 1;
    game_update(&game, &input);
    assert(game.enemies[0].hp == 4);

    puts("PS2 adaptation gameplay tests: PASS");
    return 0;
}
