#include "player.h"
#include "raymath.h"
#include "world.h"
#include "stdbool.h"
#include "math.h"

bool collidesWithWorld(Vector2 position, Vector2 size, const World *world) {
    float epsilon = 0.000001f;

    float left = position.x;
    float right = position.x + size.x;
    float top = position.y;
    float bottom = position.y + size.y;

    float start_x = floor(left/TILE_SIZE);
    float end_x = floor((right-epsilon)/TILE_SIZE);

    float start_y = floor(top/TILE_SIZE);
    float end_y = floor((bottom-epsilon)/TILE_SIZE);

    for (int y = start_y; y<end_y; y++) {
        for (int x = start_x; x<end_x; x++) {
            if ((*world).world[y][x] == TILE_WALL) {
                return true;
            }
        }
    }
    return false;
}

void updatePlayer(Player *player, World *world) {
    Vector2 direction = {0,0};

    if (IsKeyDown(KEY_W)) direction.y -= 1;
    if (IsKeyDown(KEY_A)) direction.x -= 1;
    if (IsKeyDown(KEY_S)) direction.y += 1;
    if (IsKeyDown(KEY_D)) direction.x += 1;

    // (*player).position = Vector2Add(
    //     (*player).position,
    //     Vector2Scale(direction, (*player).speed*GetFrameTime()));

    Vector2 proposed_position = Vector2Add(
        (*player).position,
        Vector2Scale(direction, (*player).speed*GetFrameTime()));
    if (!collidesWithWorld(proposed_position, (Vector2){16,16}, world)) {
        (*player).position = proposed_position;
    }
    
}

void drawPlayer(Player *player) {
    DrawRectangle(
        (int)(*player).position.x,
        (int)(*player).position.y,
        8,8, BLACK
    );
}
