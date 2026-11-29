#include "raylib.h"
#include "building.h"
#include "world.h"

Types active_tile = TILE_FLOOR;

bool place_tile(World* world, Player player, int tile_x, int tile_y, Types tile_type) {
    bool setted = set_tile(world, tile_x, tile_y, tile_type);

    if (tile_type == TILE_FLOOR) {
        update_hull(world,tile_x,tile_y);
    }
    return setted;
}

bool remove_tile(World* world, Player player, int tile_x, int tile_y) {
    Types tile = get_tile(world, tile_x,tile_y);
    if (!can_remove_tile(world, player, tile_x, tile_y)) {
        return false;
    };
    bool setted = set_tile(world,tile_x,tile_y,TILE_EMPTY);

    switch (tile) {
        case TILE_WALL:
            set_tile(world,tile_x,tile_y,TILE_FLOOR);
            update_hull(world,tile_x,tile_y);
        case TILE_FLOOR:
            update_hull(world,tile_x,tile_y);
        default:
            return setted;
    }
    return setted;
}

bool can_remove_tile(const World* world, Player player, int tile_x, int tile_y) {
    Types tile = get_tile(world, tile_x, tile_y);

    if (tile == TILE_WALL) {
        if (has_adjacent_tile(world, tile_x, tile_y, TILE_EMPTY, true)) {
            update_hull(world,tile_x,tile_y);
            return false;
        }
    }
    return true;
}

bool can_place_tile(const World *world, Player player, int tile_x, int tile_y, Types type) {
    switch (type) {
        case TILE_FLOOR:
            if (!get_tile(world, tile_x, tile_y) == TILE_EMPTY && !get_tile(world, tile_x, tile_y) == TILE_WALL)

            if (!has_adjacent_tile(world,tile_x,tile_y,TILE_FLOOR,false)) {
                return false;
            }
        case TILE_WALL:
            if (!has_adjacent_tile(world,tile_x,tile_y,TILE_FLOOR,true)) {
                return false;
            }
        default:
            return true;
    };
}

bool has_adjacent_tile(const World *world, int x, int y, Types required_type, bool diagonals) {
    int dir_count = diagonals ? 8 : 4;

    for (int i = 0; i < dir_count; i++) {
        int neighbour_x = x+dir_offsets[i].x;
        int neighbour_y = y+dir_offsets[i].y;

        Types neighbour = get_tile(world, neighbour_x,neighbour_y);
        if (neighbour == required_type) {
            return true;
        }
    }
    return false;

}
