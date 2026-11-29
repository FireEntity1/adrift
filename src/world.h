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

TileAddress tile_to_chunk(World world, int tile_x, int tile_y);
bool set_tile(World *world, int tile_x, int tile_y,Types type);
Chunk *create_chunk(World *world, int chunk_x, int chunk_y);
Chunk *find_chunk(World *world, int chunk_x, int chunk_y);
Types get_tile(const World *world, int tile_x, int tile_y);

bool initWorld(World*world);

extern const TileProperties tile_properties[TILE_COUNT];

bool generate_starting_vessel(World *world);

#endif
