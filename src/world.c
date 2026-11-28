#include "world.h"

void initWorld(World *world) {
    for (int y = 0; y<WORLD_SIZE; y++) {
        for (int x = 0; x<WORLD_SIZE; x++) {
            (*world).world[y][x] = TILE_EMPTY;
        }
    };
}
