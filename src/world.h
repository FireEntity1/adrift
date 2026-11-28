#ifndef WORLD_H
#define WORLD_H

#include "stdbool.h"

#define TILE_SIZE 16
#define WORLD_SIZE 8

typedef enum Types {
    TILE_EMPTY,
    TILE_FLOOR,
    TILE_WALL,
} Types;

struct Tile {
    char name[50];
    bool under_player;
};

typedef struct World{
    Types world[WORLD_SIZE][WORLD_SIZE];
} World;

void initWorld(World*world);

#endif
