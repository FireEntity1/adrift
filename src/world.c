#include "world.h"
#include "raylib.h"
#include "math.h"
#include "stdlib.h"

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

void init_world(World *world) {
    (*world).chunk_count = 0;
    (*world).chunk_capacity = INIT_CHUNKS;

    (*world).chunks = malloc(
        (*world).chunk_capacity * sizeof(Chunk)
    );

    if ((*world).chunks == NULL) {
        (*world).chunk_capacity = 0;
    }

    return;
}

// void initWorld(World *world) {
//     for (int y = 0; y<WORLD_SIZE; y++) {
//         for (int x = 0; x<WORLD_SIZE; x++) {
//             (*world).world[y][x] = TILE_EMPTY;
//         }
//     };
// }

TileAddress tile_to_chunk(World world, int tile_x, int tile_y) {
    int chunk_x = (int)loor((double)tile_x / CHUNK_SIZE);
    int chunk_y = (int)floor((double)tile_y / CHUNK_SIZE);

    int local_x = tile_x - chunk_x * CHUNK_SIZE;
    int local_y = tile_y - chunk_y * CHUNK_SIZE;

    TileAddress addr = {
        chunk_x,
        chunk_y,
        local_x,
        local_y
    };
    return addr;
}

Chunk *find_chunk(World *world, int chunk_x, int chunk_y) {
    for (int i = 0;i < world->chunk_count;i++) {
        Chunk current_chunk = world->chunks[i];

        if (current_chunk.chunk_x == chunk_x && current_chunk.chunk_y == chunk_y) {
            return &(world->chunks[i]);
        }
    }
    return NULL;
}

Chunk *create_chunk(World *world, int chunk_x, int chunk_y) {
    Chunk *existing = find_chunk(world, chunk_x, chunk_y);
    if (existing!=NULL) {
        return existing;
    }

    if (world->chunk_count == world->chunk_capacity) {
        int new_capacity = world->chunk_capacity*2;

        Chunk *temp = realloc(world->chunks,new_capacity*sizeof(Chunk));

        if (temp == NULL) {
            return;
        }

        world->chunk_capacity = new_capacity;
        world->chunks = temp;
    }
    Chunk *new_chunk = &world->chunks[world->chunk_count];
    new_chunk->chunk_x = chunk_x;
    new_chunk->chunk_y = chunk_y;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            new_chunk->tiles[y][x] = TILE_EMPTY;
        }
    }
    world->chunk_count++;
    return new_chunk;
}