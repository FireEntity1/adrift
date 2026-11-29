#include "player.h"
#include "raymath.h"
#include "world.h"
#include "stdbool.h"
#include "math.h"

int active_tool = 0;

bool collidesWithWorld(Vector2 position, Vector2 size, const World *world) {
    float epsilon = 0.0001f;

    float left = position.x;
    float right = position.x + size.x;
    float top = position.y;
    float bottom = position.y + size.y;

    float start_x = floor(left/TILE_SIZE);
    float end_x = floor((right-epsilon)/TILE_SIZE);

    float start_y = floor(top/TILE_SIZE);
    float end_y = floor((bottom-epsilon)/TILE_SIZE);

    for (int y = start_y; y<=end_y; y++) {
        for (int x = start_x; x<=end_x; x++) {
            if (x < 0 || x >= WORLD_SIZE || y < 0 || y >= WORLD_SIZE) {
                return false;
            }

            if (tile_properties[get_tile(world,x,y)].has_collision) {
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

    // Vector2 proposed_position = Vector2Add(
    //     (*player).position,
    //     Vector2Scale(direction, (*player).speed*GetFrameTime()));
    // if (!collidesWithWorld(proposed_position, (Vector2){16,16}, world)) {
    //     (*player).position = proposed_position;
    // }

    bool change_x = false;
    
    float proposed_position_x = (*player).position.x + (direction.x*(*player).speed*GetFrameTime());
    if (!collidesWithWorld((Vector2){proposed_position_x, player->position.y},(Vector2){8,8},world)) {
        change_x = true;
    } else if (direction.x > 0) {
        player->position.x = floorf((proposed_position_x+8)/TILE_SIZE) * TILE_SIZE - 8;
    } else if (direction.x < 0) {
        player->position.x = (floorf(proposed_position_x/TILE_SIZE) + 1) * TILE_SIZE;
    };

    float proposed_position_y = (*player).position.y + (direction.y*(*player).speed*GetFrameTime());
    if (!collidesWithWorld((Vector2){player->position.x, proposed_position_y},(Vector2){8,8},world)) {
        (*player).position.y = proposed_position_y;
    } else if (direction.y > 0) {
        player->position.y = floorf((proposed_position_y+8)/TILE_SIZE) * TILE_SIZE - 8;
    } else if (direction.y < 0) {
        player->position.y = (floorf(proposed_position_y/TILE_SIZE) + 1) * TILE_SIZE;
    };

    if (change_x == true) {
        (*player).position.x = proposed_position_x;
    };
    
}

void drawPlayer(Player *player) {
    DrawRectangle(
        (int)roundf((*player).position.x),
        (int)roundf((*player).position.y),
        8,8, BLACK
    );
}
