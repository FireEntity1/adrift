#include "interaction.h"
#include "raylib.h"
#include "world.h"
#include "math.h"
#include "stdbool.h"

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
    if (distance <= 50.0) {
        return true;
    }
    return false;
}
