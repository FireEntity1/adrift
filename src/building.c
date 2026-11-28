#include "raylib.h"
#include "building.h"
#include "world.h"

Types active_tile = TILE_EMPTY;

bool place_tile(World* world, Player player, int tile_x, int tile_y, Types tile_type) {
    (*world).world[tile_y][tile_x] = tile_type;
    return true;
}

bool remove_tile(World* world, Player player, int tile_x, int tile_y) {
    (*world).world[tile_y][tile_x] = TILE_EMPTY;
    return true;
}
