#ifndef WORLD_H
#define WORLD_H

#include "stdbool.h"
#include "raylib.h"

#define TILE_SIZE 16
#define CHUNK_SIZE 16

#define INIT_CHUNKS 4


typedef enum Types {
    TILE_EMPTY,
    TILE_FLOOR,
    TILE_WALL,
    TILE_DOOR,
    TILE_COUNT,
} Types;

typedef enum DoorState {
    DOOR_CLOSED,
    DOOR_OPEN
} DoorState;

typedef struct TileProperties {
    char name[50];
    bool has_collision;
    bool interactible;
    bool destructible;
    Color colour;
    float max_health;
} TileProperties;

typedef struct TileAddress {
    int chunk_x;
    int chunk_y;
    
    int local_x;
    int local_y;
} TileAddress;

typedef struct Tile {
    Types type;
    float health;
    DoorState door_state;
    int region_id;
} Tile;

typedef struct Chunk {
    int chunk_x;
    int chunk_y;
    
    Tile tiles[CHUNK_SIZE][CHUNK_SIZE];
} Chunk;

typedef struct World {
    Chunk *chunks;
    
    int chunk_count;
    int chunk_capacity;
} World;

typedef struct TileCoord {
    int x;
    int y;
} TileCoord;

static const TileCoord dir_offsets[8] = {
    {0,-1},
    {0,1},
    {-1,0},
    {1,0},

    {-1,-1},
    {1,-1},
    {-1,1},
    {1,1}
};

TileAddress tile_to_chunk(World world, int tile_x, int tile_y);
bool set_tile(World *world, int tile_x, int tile_y,Types type);
Chunk *create_chunk(World *world, int chunk_x, int chunk_y);
Chunk *find_chunk(World *world, int chunk_x, int chunk_y);
Types get_tile(const World *world, int tile_x, int tile_y);

bool initWorld(World*world);

extern const TileProperties tile_properties[TILE_COUNT];

bool generate_starting_vessel(World *world);

void update_hull(World *world, int x, int y);

int flood_fill(const World *world, int x, int y);

bool is_ship_connected(const World*world);

Tile *get_tile_data(const World *world, int x, int y);

#endif
