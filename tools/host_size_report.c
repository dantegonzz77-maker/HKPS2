#include <stdio.h>
#include "game.h"

int main(void)
{
    printf("GameState: %lu bytes\n", (unsigned long)sizeof(GameState));
    printf("GameEnemy: %lu bytes\n", (unsigned long)sizeof(GameEnemy));
    printf("GameRoomDefinition: %lu bytes\n", (unsigned long)sizeof(GameRoomDefinition));
    printf("All room definitions: %lu bytes\n", (unsigned long)sizeof(game_rooms));
    return 0;
}
