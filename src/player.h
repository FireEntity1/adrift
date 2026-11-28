#ifndef PLAYER_H
#define PLAYER_H

#include "world.h"
#include "raylib.h"

typedef struct {
    Vector2 position;
    float speed;
    int health;
} Player;

void updatePlayer(Player *player, World *world);
void drawPlayer(Player*player);

#endif
