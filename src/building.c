#include "raylib.h"
#include "building.h"
#include "world.h"
#include "interaction.h"
#include "stdlib.h"

Types active_tile = TILE_FLOOR;

bool place_tile(World* world, Player player, int tile_x, int tile_y, Types tile_type) {
    if (!can_place_tile(world, player, tile_x, tile_y, tile_type)) return false;

    Tile *tile = get_tile_data(world, tile_x, tile_y);
    Tile original = {0};

    if (tile != NULL) {
        original = *tile;
    }

    if (!set_tile(world, tile_x,tile_y,tile_type)) return false;

    if (original.type == TILE_FLOOR && tile_type == TILE_WALL) {
        if (!is_ship_connected(world)) {
            Tile *target = get_tile_data(world, tile_x, tile_y);
            *target = original;
            return false;
        }
    }

    if (tile_type == TILE_FLOOR) {
        update_hull(world,tile_x,tile_y);
    }
    return true;
}

bool is_ship_connected(const World *world) {
    int floors = 0;
    bool found_start = false;

    TileCoord start_tile = {0,0};

    for (int i = 0; i < world->chunk_count;i++) {
        for (int y=0;y<CHUNK_SIZE;y++) {
            for (int x=0;x<CHUNK_SIZE;x++) {
                int nx = CHUNK_SIZE*world->chunks[i].chunk_x + x;
                int ny = CHUNK_SIZE*world->chunks[i].chunk_y + y;

                if (get_tile(world,nx,ny) == TILE_FLOOR) {
                    floors++;

                    if (found_start == false) {
                        found_start = true;
                        start_tile = (TileCoord){nx,ny};
                    }

                }
            }
        }
    }
    if (floors == 0) {
        return false;
    }
    int connected_floors = flood_fill(world,start_tile.x,start_tile.y);
    
    return floors == connected_floors;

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
            set_tile(world,tile_x,tile_y,TILE_EMPTY);
            if (is_ship_connected(world)==false) {
                set_tile(world,tile_x,tile_y,TILE_FLOOR);
            }
            update_hull(world,tile_x,tile_y);
            return true;
        case TILE_DOOR:
            return set_tile(world, tile_x, tile_y, TILE_FLOOR);
        default:
            return setted;
    }
    return setted;
}

bool can_remove_tile(World* world, Player player, int tile_x, int tile_y) {
    Types tile = get_tile(world, tile_x, tile_y);

    if (tile == TILE_EMPTY) return false;

    if (tile == TILE_WALL) {
        return !has_adjacent_tile(world, tile_x, tile_y, TILE_EMPTY, true);
    }

    if (tile == TILE_DOOR) {
        return true;
    }

    return true;
}

bool can_place_tile(const World *world, Player player, int tile_x, int tile_y, Types type) {

    Types current = get_tile(world, tile_x, tile_y);

    switch (type) {
        case TILE_FLOOR:
            if (current != TILE_EMPTY && current != TILE_WALL) {
                return false;
            }
            if (current == TILE_DOOR) return true;
            return has_adjacent_tile(world,tile_x,tile_y,TILE_FLOOR,false);
        case TILE_WALL:
            if (current != TILE_EMPTY && current != TILE_FLOOR) {
                return false;
            }
            return has_adjacent_tile(world,tile_x,tile_y, TILE_FLOOR,true);
        case TILE_DOOR:
            if (current != TILE_FLOOR) return false;
            
            if (get_tile(world, tile_x+1,tile_y) == TILE_WALL && get_tile(world, tile_x-1,tile_y) == TILE_WALL) return true;
            if (get_tile(world, tile_x,tile_y+1) == TILE_WALL && get_tile(world, tile_x,tile_y-1) == TILE_WALL) return true;
            return false;

        default:
            return false;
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
