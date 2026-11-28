#ifndef PLAYER_H
#define PLAYER_H

#include "world.h"
#include "raylib.h"

#define PLAYER_SIZE 8

typedef struct {
    Vector2 position;
    float speed;
    int health;
} Player;

typedef enum Tools {
    NONE,
    BUILD,
    ATTACK,
    TOOL_COUNT
} Tools;

extern int active_tool;

void updatePlayer(Player *player, World *world);
void drawPlayer(Player*player);

#endif
