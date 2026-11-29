#ifndef WORLD_H
#define WORLD_H

#include "stdbool.h"
#include "raylib.h"

#define TILE_SIZE 16
#define WORLD_SIZE 8
#define CHUNK_SIZE 16

#define INIT_CHUNKS 4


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

typedef struct TileAddress {
    int chunk_x;
    int chunk_y;

    int local_x;
    int local_y;
} TileAddress;

TileAddress tile_to_chunk(World world, int tile_x, int tile_y);

typedef struct Chunk {
    int chunk_x;
    int chunk_y;

    Types tiles[CHUNK_SIZE][CHUNK_SIZE];
} Chunk;

typedef struct World {
    Chunk *chunks;

    int chunk_count;
    int chunk_capacity;
} World;

void initWorld(World*world);

extern const TileProperties tile_properties[TILE_COUNT];

#endif
