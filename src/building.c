#include "raylib.h"
#include "building.h"
#include "world.h"

Types active_tile = TILE_EMPTY;

bool place_tile(World* world, Player player, int tile_x, int tile_y, Types tile_type) {
    set_tile(&world, tile_x, tile_y, tile_type);
    return true;
}

bool remove_tile(World* world, Player player, int tile_x, int tile_y) {
    set_tile(&world,tile_x,tile_y,TILE_EMPTY);
    return true;
}
