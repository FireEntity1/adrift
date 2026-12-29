#include "interaction.h"
#include "raylib.h"
#include "world.h"
#include "math.h"
#include "stdbool.h"
#include "tile.h"
#include "player.h"
#include "stdlib.h"

Vector2 get_grid_mouse_position(float scale, float offset_x, float offset_y, Camera2D camera) {
    Vector2 pos = GetMousePosition();
    Vector2 adjusted_pos = {
        (pos.x - offset_x)/scale,
        (pos.y - offset_y)/scale
    };
    
    Vector2 pos_world = GetScreenToWorld2D(adjusted_pos, camera);

    int tile_x = (int)floorf(pos_world.x/TILE_SIZE);
    int tile_y = (int)floorf(pos_world.y/TILE_SIZE);

    return (Vector2){tile_x, tile_y};

}

bool validate_distance(Vector2 player_pos, Vector2 mouse_tile) {
    Vector2 mouse_pos = (Vector2){mouse_tile.x*TILE_SIZE,mouse_tile.y*TILE_SIZE};
    double distance = sqrt(pow((player_pos.x-mouse_pos.x),2)+pow((player_pos.y-mouse_pos.y),2));
    if (distance <= RANGE) {
        return true;
    }
    return false;
}

bool check_player_overlap(Vector2 player_pos, Vector2 mouse_tile) {

    Rectangle player = {
        player_pos.x,
        player_pos.y,
        PLAYER_SIZE,
        PLAYER_SIZE
    };
    Rectangle tile = {
        mouse_tile.x * TILE_SIZE,
        mouse_tile.y * TILE_SIZE,
        TILE_SIZE,
        TILE_SIZE
    };

    return CheckCollisionRecs(player,tile);
}

bool interact_with_tile(World *world, const Player *player, int x, int y) {
    Tile *tile = get_tile_data(world,x,y);

    if (tile == NULL) return false;

    if (!tile_properties[tile->type].interactible) return false;

    switch (tile->type) {
        case TILE_DOOR:
            return toggle_door(world, x, y, player);
        default:
            return false;
    }
}
