#ifndef HKPS2_GAME_H
#define HKPS2_GAME_H

#include <stdint.h>

#define GAME_ROOM_COUNT 8
#define GAME_PLATFORM_MAX 4
#define GAME_ABILITY_DOUBLE_JUMP 0x01u
#define GAME_ABILITY_FOCUS 0x02u

typedef struct {
    int left;
    int right;
    int jump_pressed;
    int slash_pressed;
    int pause_pressed;
    int dash_pressed;
    int heal_pressed;
    int map_pressed;
} GameInput;

typedef struct {
    float x;
    int8_t direction;
    uint8_t hp;
    uint8_t reserved[2];
} GameEnemy;

typedef struct {
    float x;
    float y;
    float width;
} GamePlatform;

typedef enum {
    ROOM_THEME_MOSS = 0,
    ROOM_THEME_CRYSTAL,
    ROOM_THEME_ASH,
    ROOM_THEME_GARDEN,
    ROOM_THEME_TOWER,
    ROOM_THEME_ABYSS,
    ROOM_THEME_FROST,
    ROOM_THEME_FORGE
} GameRoomTheme;

typedef struct {
    GamePlatform platforms[GAME_PLATFORM_MAX];
    float enemy_start;
    float enemy_min;
    float enemy_max;
    float geo_x;
    float hazard_x;
    float hazard_width;
    float relic_x;
    float relic_y;
    uint8_t theme;
    uint8_t enemy_hp;
    uint8_t is_boss;
    uint8_t ability_reward;
} GameRoomDefinition;

typedef struct {
    float player_x;
    float player_y;
    float velocity_x;
    float velocity_y;
    int player_facing;
    int grounded;
    int player_hp;
    int soul;
    int paused;
    int slash_frames;
    int slash_cooldown;
    int hurt_frames;
    int contact_cooldown;
    int dash_frames;
    int dash_cooldown;
    int healing_cooldown;
    int jumps_used;
    int map_visible;
    uint8_t abilities;
    uint8_t reserved_abilities[3];
    int room_index;
    int checkpoint_room;
    float checkpoint_x;
    unsigned int geo;
    uint8_t geo_collected[GAME_ROOM_COUNT];
    uint8_t ability_collected[GAME_ROOM_COUNT];
    GameEnemy enemies[GAME_ROOM_COUNT];
    uint8_t game_complete;
    uint8_t reserved_state[3];
    uint32_t frame_count;
} GameState;

extern const GameRoomDefinition game_rooms[GAME_ROOM_COUNT];

void game_init(GameState *game);
void game_update(GameState *game, const GameInput *input);

#endif
