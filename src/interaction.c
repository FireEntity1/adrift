#include "interaction.h"
#include "raylib.h"
#include "world.h"
#include "math.h"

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
