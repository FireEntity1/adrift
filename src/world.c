#include "world.h"
#include "raylib.h"

const TileProperties tile_properties[TILE_COUNT] = {
    [TILE_EMPTY] = {
        .name = "empty",
        .has_collision = false,
        .interactible = false,
        .destructible = false,
        .colour = BLACK,
    },
    [TILE_WALL] = {
        .name = "empty",
        .has_collision = true,
        .interactible = false,
        .destructible = true,
        .colour = GRAY,
    },
    [TILE_FLOOR] = {
        .name = "empty",
        .has_collision = false,
        .interactible = false,
        .destructible = true,
        .colour = LIGHTGRAY,
    }
};

void initWorld(World *world) {
    for (int y = 0; y<WORLD_SIZE; y++) {
        for (int x = 0; x<WORLD_SIZE; x++) {
            (*world).world[y][x] = TILE_EMPTY;
        }
    };
}
