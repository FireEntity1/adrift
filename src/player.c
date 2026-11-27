#include "player.h"
#include "raymath.h"

void updatePlayer(Player *player) {
    Vector2 direction = {0,0};

    if (IsKeyDown(KEY_W)) direction.y -= 1;
    if (IsKeyDown(KEY_A)) direction.x -= 1;
    if (IsKeyDown(KEY_S)) direction.y += 1;
    if (IsKeyDown(KEY_D)) direction.x += 1;

    direction = Vector2Normalize(direction);

    (*player).position = Vector2Add(
        (*player).position,
        Vector2Scale(direction, (*player).speed*GetFrameTime()));
}

void drawPlayer(Player *player) {
    DrawRectangle(
        (int)(*player).position.x,
        (int)(*player).position.y,
        8,8, BLACK
    );
}
