#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct {
    Vector2 position;
    float speed;
    int health;
} Player;

void updatePlayer(Player *player);
void drawPlayer(Player*player);

#endif
