#ifndef WORLD_H
#define WORLD_H

#include "stdbool.h"
#include "raylib.h"

#define TILE_SIZE 16
#define WORLD_SIZE 8

typedef enum Types {
    TILE_EMPTY,
    TILE_FLOOR,
    TILE_WALL,
    TILE_COUNT,
} Types;

typedef struct TileProperties {
    char name[50];
    bool has_collision;
    bool interactible;
    bool destructible;
    Color colour;
} TileProperties;

typedef struct World{
    Types world[WORLD_SIZE][WORLD_SIZE];
} World;

void initWorld(World*world);

extern const TileProperties tile_properties[TILE_COUNT];

#endif
