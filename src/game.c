#include "game.h"
#include "memory_budget.h"

#include <stddef.h>
#include <string.h>

typedef char hk_game_state_must_fit_reserved_budget[
    (sizeof(GameState) <= HK_BUDGET_GAME_STATE) ? 1 : -1];

typedef char hk_room_definitions_are_bounded[
    (sizeof(game_rooms) <= HK_BUDGET_ACTIVE_ROOM) ? 1 : -1];

#define FLOOR_Y 410.0f
#define PLAYER_W 28.0f
#define PLAYER_H 46.0f
#define ROOM_LEFT 24.0f
#define ROOM_RIGHT 616.0f
#define DASH_SPEED 7.2f
#define DASH_LENGTH 10
#define DASH_COOLDOWN 54
#define GRAVITY 0.43f
#define MAX_FALL_SPEED 9.0f
#define WALK_SPEED 3.0f
#define GEO_VALUE 5u
#define SOUL_PER_HIT 2
#define SOUL_TO_HEAL 3
#define HEAL_COOLDOWN 72

/* Eight original rooms. Geometry is compact static data; no room heap allocation. */
const GameRoomDefinition game_rooms[GAME_ROOM_COUNT] = {
    /* 0: Mossway Outpost */
    {{{312.0f, 320.0f, 104.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
     438.0f, 318.0f, 548.0f, 276.0f, 0.0f, 0.0f, 0.0f, 0.0f, ROOM_THEME_MOSS, 4u, 0u, 0u},
    /* 1: Prism Grotto */
    {{{126.0f, 342.0f, 100.0f}, {322.0f, 286.0f, 118.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
     430.0f, 300.0f, 552.0f, 245.0f, 0.0f, 0.0f, 0.0f, 0.0f, ROOM_THEME_CRYSTAL, 5u, 0u, 0u},
    /* 2: Cinder Quarry — grants the double-jump relic */
    {{{170.0f, 330.0f, 110.0f}, {405.0f, 294.0f, 104.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
     494.0f, 330.0f, 556.0f, 290.0f, 346.0f, 76.0f, 548.0f, 365.0f, ROOM_THEME_ASH, 5u, 0u, GAME_ABILITY_DOUBLE_JUMP},
    /* 3: Drowned Conservatory */
    {{{90.0f, 346.0f, 94.0f}, {274.0f, 302.0f, 112.0f}, {468.0f, 346.0f, 96.0f}, {0.0f, 0.0f, 0.0f}},
     390.0f, 306.0f, 542.0f, 215.0f, 0.0f, 0.0f, 0.0f, 0.0f, ROOM_THEME_GARDEN, 6u, 0u, 0u},
    /* 4: Inverted Belfry — unlocks Focus/healing */
    {{{136.0f, 300.0f, 112.0f}, {348.0f, 250.0f, 108.0f}, {500.0f, 322.0f, 78.0f}, {0.0f, 0.0f, 0.0f}},
     285.0f, 90.0f, 548.0f, 432.0f, 0.0f, 0.0f, 520.0f, 280.0f, ROOM_THEME_TOWER, 7u, 0u, GAME_ABILITY_FOCUS},
    /* 5: Frostglass Gallery */
    {{{104.0f, 342.0f, 94.0f}, {264.0f, 286.0f, 100.0f}, {448.0f, 324.0f, 112.0f}, {0.0f, 0.0f, 0.0f}},
     370.0f, 270.0f, 560.0f, 198.0f, 0.0f, 0.0f, 0.0f, 0.0f, ROOM_THEME_FROST, 8u, 0u, 0u},
    /* 6: Ember Foundry */
    {{{86.0f, 344.0f, 100.0f}, {240.0f, 290.0f, 110.0f}, {420.0f, 344.0f, 104.0f}, {0.0f, 0.0f, 0.0f}},
     515.0f, 330.0f, 565.0f, 286.0f, 330.0f, 64.0f, 0.0f, 0.0f, ROOM_THEME_FORGE, 10u, 0u, 0u},
    /* 7: The Quiet Chasm — original final guardian */
    {{{180.0f, 330.0f, 92.0f}, {368.0f, 286.0f, 108.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
     484.0f, 350.0f, 548.0f, 310.0f, 0.0f, 0.0f, 0.0f, 0.0f, ROOM_THEME_ABYSS, 24u, 1u, 0u}
};

static float clampf(float value, float low, float high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static GameEnemy *active_enemy(GameState *game)
{
    return &game->enemies[game->room_index];
}

static void enter_room(GameState *game, int room, float x)
{
    if (room < 0 || room >= GAME_ROOM_COUNT) return;
    game->room_index = room;
    game->player_x = x;
    game->player_y = FLOOR_Y - PLAYER_H;
    game->velocity_x = 0.0f;
    game->velocity_y = 0.0f;
    game->grounded = 1;
    game->dash_frames = 0;
    game->jumps_used = 0;
    game->checkpoint_room = room;
    game->checkpoint_x = x;
}

static void damage_player(GameState *game)
{
    if (game->contact_cooldown > 0 || game->hurt_frames > 0 || game->dash_frames > 0)
        return;
    if (game->player_hp > 0) game->player_hp--;
    game->hurt_frames = 45;
    game->contact_cooldown = 60;
    if (game->player_hp == 0) {
        game->player_hp = 5;
        enter_room(game, game->checkpoint_room, game->checkpoint_x);
    }
}

void game_init(GameState *game)
{
    int i;
    if (!game) return;
    /* Initialize every byte, including reserved fields and structure padding. */
    memset(game, 0, sizeof(*game));
    game->player_x = 84.0f;
    game->player_y = FLOOR_Y - PLAYER_H;
    game->velocity_x = 0.0f;
    game->velocity_y = 0.0f;
    game->player_facing = 1;
    game->grounded = 1;
    game->player_hp = 5;
    game->soul = 0;
    game->paused = 0;
    game->slash_frames = 0;
    game->slash_cooldown = 0;
    game->hurt_frames = 0;
    game->contact_cooldown = 0;
    game->dash_frames = 0;
    game->dash_cooldown = 0;
    game->healing_cooldown = 0;
    game->jumps_used = 0;
    game->map_visible = 0;
    game->abilities = 0;
    game->room_index = 0;
    game->checkpoint_room = 0;
    game->checkpoint_x = 84.0f;
    game->geo = 0;
    game->game_complete = 0;
    game->frame_count = 0;
    for (i = 0; i < GAME_ROOM_COUNT; ++i) {
        game->geo_collected[i] = 0;
        game->ability_collected[i] = 0;
        game->enemies[i].x = game_rooms[i].enemy_start;
        game->enemies[i].direction = (int8_t)(i == 4 ? -1 : 1);
        game->enemies[i].hp = game_rooms[i].enemy_hp;
        game->enemies[i].reserved[0] = 0;
        game->enemies[i].reserved[1] = 0;
    }
}

void game_update(GameState *game, const GameInput *input)
{
    float old_bottom;
    float next_bottom;
    float distance;
    GameEnemy *enemy;
    const GameRoomDefinition *room;
    int is_dashing = 0;
    int i;

    if (!game || !input) return;
    /* Reject corrupt room indices before indexing any per-room array. */
    if (game->room_index < 0 || game->room_index >= GAME_ROOM_COUNT) return;
    if (game->game_complete) return;
    if (input->pause_pressed) game->paused = !game->paused;
    if (input->map_pressed && !game->paused) game->map_visible = !game->map_visible;
    if (game->paused || game->map_visible) return;

    game->frame_count++;
    if (game->slash_frames > 0) game->slash_frames--;
    if (game->slash_cooldown > 0) game->slash_cooldown--;
    if (game->hurt_frames > 0) game->hurt_frames--;
    if (game->contact_cooldown > 0) game->contact_cooldown--;
    if (game->dash_cooldown > 0) game->dash_cooldown--;
    if (game->healing_cooldown > 0) game->healing_cooldown--;

    room = &game_rooms[game->room_index];

    /*
     * Resolve facing before starting a dash so a simultaneous direction +
     * dash press uses the newly requested direction, not the previous one.
     */
    if (input->left && !input->right)
        game->player_facing = -1;
    else if (input->right && !input->left)
        game->player_facing = 1;

    if (input->dash_pressed && game->dash_cooldown == 0) {
        game->dash_frames = DASH_LENGTH;
        game->dash_cooldown = DASH_COOLDOWN;
        game->velocity_x = DASH_SPEED * (float)game->player_facing;
        game->velocity_y = 0.0f;
        game->grounded = 0;
    }

    if (game->dash_frames > 0) {
        is_dashing = 1;
        game->dash_frames--;
        game->velocity_x = DASH_SPEED * (float)game->player_facing;
        game->velocity_y = 0.0f;
    } else {
        if (input->left && !input->right) {
            game->velocity_x = -WALK_SPEED;
            game->player_facing = -1;
        } else if (input->right && !input->left) {
            game->velocity_x = WALK_SPEED;
            game->player_facing = 1;
        } else {
            game->velocity_x *= 0.72f;
            if (game->velocity_x > -0.12f && game->velocity_x < 0.12f)
                game->velocity_x = 0.0f;
        }
        if (input->jump_pressed &&
            (game->grounded || ((game->abilities & GAME_ABILITY_DOUBLE_JUMP) && game->jumps_used < 2))) {
            game->velocity_y = -8.8f;
            game->grounded = 0;
            game->jumps_used++;
        }
        if (input->heal_pressed && (game->abilities & GAME_ABILITY_FOCUS) &&
            game->soul >= SOUL_TO_HEAL && game->player_hp < 5 && game->healing_cooldown == 0) {
            game->soul -= SOUL_TO_HEAL;
            game->player_hp++;
            game->healing_cooldown = HEAL_COOLDOWN;
        }
        game->velocity_y += GRAVITY;
        if (game->velocity_y > MAX_FALL_SPEED) game->velocity_y = MAX_FALL_SPEED;
    }

    if (input->slash_pressed && game->slash_cooldown == 0) {
        float reach = room->is_boss ? 104.0f : 82.0f;
        game->slash_frames = 9;
        game->slash_cooldown = 17;
        enemy = active_enemy(game);
        if (enemy->hp > 0 &&
            game->player_y + PLAYER_H > (room->is_boss ? 315.0f : 369.0f) &&
            game->player_y < (room->is_boss ? 397.0f : 410.0f)) {
            distance = enemy->x - (game->player_x + PLAYER_W * 0.5f);
            if ((game->player_facing > 0 && distance >= 0.0f && distance < reach) ||
                (game->player_facing < 0 && distance <= 0.0f && distance > -reach)) {
                enemy->hp--;
                game->soul += SOUL_PER_HIT;
                if (game->soul > 10) game->soul = 10;
                if (room->is_boss && enemy->hp == 0) game->game_complete = 1;
            }
        }
    }

    old_bottom = game->player_y + PLAYER_H;
    game->player_x += game->velocity_x;
    game->player_y += game->velocity_y;
    game->player_x = clampf(game->player_x, ROOM_LEFT - 1.0f, ROOM_RIGHT - PLAYER_W + 1.0f);

    next_bottom = game->player_y + PLAYER_H;
    game->grounded = 0;
    if (game->velocity_y >= 0.0f && old_bottom <= FLOOR_Y && next_bottom >= FLOOR_Y) {
        game->player_y = FLOOR_Y - PLAYER_H;
        game->velocity_y = 0.0f;
        game->grounded = 1;
        game->jumps_used = 0; /* Recharge jumps when landing on the floor. */
    }
    for (i = 0; i < GAME_PLATFORM_MAX && !game->grounded; ++i) {
        const GamePlatform *platform = &room->platforms[i];
        if (platform->width > 0.0f && game->velocity_y >= 0.0f &&
            old_bottom <= platform->y && next_bottom >= platform->y &&
            game->player_x + PLAYER_W > platform->x &&
            game->player_x < platform->x + platform->width) {
            game->player_y = platform->y - PLAYER_H;
            game->velocity_y = 0.0f;
            game->grounded = 1;
            game->jumps_used = 0; /* Platforms recharge the jump counter too. */
        }
    }

    /* Spikes are sparse, fixed geometry; their cooldown shares the damage limiter. */
    if (room->hazard_width > 0.0f && game->grounded && !is_dashing &&
        game->player_y + PLAYER_H > 397.0f &&
        game->player_x + PLAYER_W > room->hazard_x &&
        game->player_x < room->hazard_x + room->hazard_width) {
        damage_player(game);
    }

    if (game->player_x >= ROOM_RIGHT - PLAYER_W && game->room_index < GAME_ROOM_COUNT - 1) {
        enter_room(game, game->room_index + 1, ROOM_LEFT + 2.0f);
    } else if (game->player_x <= ROOM_LEFT && game->room_index > 0) {
        enter_room(game, game->room_index - 1, ROOM_RIGHT - PLAYER_W - 2.0f);
    }

    room = &game_rooms[game->room_index];
    if (!game->geo_collected[game->room_index] &&
        game->player_x + PLAYER_W > room->geo_x - 12.0f &&
        game->player_x < room->geo_x + 12.0f &&
        game->player_y + PLAYER_H > 340.0f) {
        game->geo_collected[game->room_index] = 1;
        game->geo += GEO_VALUE;
    }

    /* Ability relics are fixed world pickups; no dynamic entity allocation. */
    if (room->ability_reward != 0u && !game->ability_collected[game->room_index] &&
        game->player_x + PLAYER_W > room->relic_x - 10.0f &&
        game->player_x < room->relic_x + 10.0f &&
        game->player_y + PLAYER_H > room->relic_y - 20.0f &&
        game->player_y < room->relic_y + 10.0f) {
        game->ability_collected[game->room_index] = 1;
        game->abilities |= room->ability_reward;
    }

    enemy = active_enemy(game);
    if (enemy->hp > 0) {
        float speed = room->is_boss ? (enemy->hp <= 12 ? 1.35f : 0.86f) : (0.52f + (float)game->room_index * 0.045f);
        enemy->x += (float)enemy->direction * speed;
        if (enemy->x < room->enemy_min) {
            enemy->x = room->enemy_min;
            enemy->direction = 1;
        } else if (enemy->x > room->enemy_max) {
            enemy->x = room->enemy_max;
            enemy->direction = -1;
        }
        /*
         * Use the visible enemy bounds on both axes. The old X-only test
         * could hurt the player while safely jumping far above an enemy.
         */
        {
            float enemy_left = enemy->x - (room->is_boss ? 30.0f : 13.0f);
            float enemy_right = enemy->x + (room->is_boss ? 34.0f : 16.0f);
            float enemy_top = room->is_boss ? 315.0f : 369.0f;
            float enemy_bottom = room->is_boss ? 397.0f : 410.0f;
            int overlap_x = game->player_x + PLAYER_W > enemy_left &&
                            game->player_x < enemy_right;
            int overlap_y = game->player_y + PLAYER_H > enemy_top &&
                            game->player_y < enemy_bottom;

            if (overlap_x && overlap_y && !is_dashing)
                damage_player(game);
        }
    }
}
