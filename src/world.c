#include "world.h"
#include "building.h"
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
        .max_health = 0
    },
    [TILE_WALL] = {
        .name = "empty",
        .has_collision = true,
        .interactible = false,
        .destructible = true,
        .colour = GRAY,
        .max_health = 50
    },
    [TILE_FLOOR] = {
        .name = "empty",
        .has_collision = false,
        .interactible = false,
        .destructible = true,
        .colour = LIGHTGRAY,
        .max_health = 100
    },
    [TILE_DOOR] = {
        .name = "Door",
        .has_collision = true,
        .interactible = true,
        .destructible = true,
        .colour = ORANGE,
        .max_health = 100
    }
};

Tile create_tile(Types type) {
    return (Tile) {
        .type = type,
        .health = tile_properties[type].max_health
    };
}

bool initWorld(World*world) {
    world->chunk_count=0;
    world->chunk_capacity=INIT_CHUNKS;
    world->chunks=malloc(world->chunk_capacity*sizeof(Chunk));

    if (world->chunks == NULL) {
        world->chunk_capacity = 0;
        return false;
    }

    return true;
}

TileAddress tile_to_chunk(World world, int tile_x, int tile_y) {
    int chunk_x = (int)floor((double)tile_x / CHUNK_SIZE);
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
            return NULL;
        }

        world->chunk_capacity = new_capacity;
        world->chunks = temp;
    }
    Chunk *new_chunk = &world->chunks[world->chunk_count];
    new_chunk->chunk_x = chunk_x;
    new_chunk->chunk_y = chunk_y;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            new_chunk->tiles[y][x] = create_tile(TILE_EMPTY);
        }
    }
    world->chunk_count++;
    return new_chunk;
}

bool set_tile(World *world, int tile_x, int tile_y,Types type) {
    TileAddress addr = tile_to_chunk(*world, tile_x, tile_y);
    Chunk *chunk = find_chunk(world, addr.chunk_x, addr.chunk_y);
    if (chunk == NULL) {
        if (type == TILE_EMPTY) return true;

        chunk = create_chunk(world, addr.chunk_x,addr.chunk_y);

        if (chunk == NULL) return false;

    }
    chunk->tiles[addr.local_y][addr.local_x] = create_tile(type);
    chunk->tiles[addr.local_y][addr.local_x].door_state = DOOR_CLOSED;
    return true;
}

Types get_tile(const World *world, int tile_x, int tile_y) {
    TileAddress addr = tile_to_chunk(*world, tile_x,tile_y);
    
    for (int i = 0; i < world->chunk_count; i++) {
        const Chunk *chunk = &world->chunks[i];
        if (chunk->chunk_x == addr.chunk_x && chunk->chunk_y==addr.chunk_y) {
            return chunk->tiles[addr.local_y][addr.local_x].type;
        }
    }
    return TILE_EMPTY;
}

Tile *get_tile_data(const World *world, int x, int y) {
    TileAddress addr = tile_to_chunk(*world, x,y);
    
    for (int i = 0; i < world->chunk_count; i++) {
        const Chunk *chunk = &world->chunks[i];
        if (chunk->chunk_x == addr.chunk_x && chunk->chunk_y==addr.chunk_y) {
            return &chunk->tiles[addr.local_y][addr.local_x];
        }
    }
    return NULL;
}

bool generate_starting_vessel(World *world) {
    Types starting_map[8][8] = {
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {2,2,2,2,2,2,2,2},
        {2,1,1,1,1,1,1,2},
        {2,1,1,1,1,1,1,2},
        {2,1,1,1,1,1,1,2},
        {2,2,2,2,2,2,2,2},
        {0,0,0,0,0,0,0,0}
    };
    for (int y = 0; y<8;y++) {
        for (int x = 0; x < 8 ; x++) {
            Types tile = starting_map[y][x];
            if (tile!=TILE_EMPTY) {
                set_tile(world,x,y,tile);
            }
        }
    }
    return true;
}

void update_hull_tile(World *world, int x, int y) {
    Types current_tile = get_tile(world, x, y);
    if (current_tile == TILE_FLOOR) return;

    bool needs_wall = has_adjacent_tile(world,x,y,TILE_FLOOR,true);
    if (current_tile == TILE_EMPTY && needs_wall == true) {
        set_tile(world, x,y,TILE_WALL);
    } else if (current_tile == TILE_WALL && !needs_wall) set_tile(world,x,y,TILE_EMPTY);
}

void update_hull(World *world, int x, int y) {
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {

            int target_x = x + dx;
            int target_y = y + dy;

            update_hull_tile(world ,target_x, target_y);
        }
    };
}

bool is_visited(const TileCoord *queue, int tail, int x, int y) {
    for (int i = 0; i < tail; i++) {
        if (queue[i].x==x && queue[i].y==y) return true;
    }
    return false;
}

int flood_fill(const World *world, int x, int y) {

    Types starting_tile = get_tile(world,x,y);

    if (starting_tile != TILE_FLOOR) return 0;

    int capacity = 64;
    int head = 0;
    int tail = 1;

    TileCoord *queue = malloc(capacity*sizeof(TileCoord));

    if (queue == NULL) return -1;

    queue[0] = (TileCoord){x,y};

    while (head < tail) {

        TileCoord current = queue[head];

        head++;

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dir_offsets[i].x;
            int ny = current.y + dir_offsets[i].y;
            Types neighbour = get_tile(world, nx, ny);
            if (neighbour != TILE_FLOOR || is_visited(queue,tail,nx,ny)) {
                continue;
            }

            if (tail >= capacity) {
                int new_capacity = capacity*2;

                TileCoord *temp = realloc(queue,new_capacity*sizeof(TileCoord));
                if (temp == NULL) {
                    free(queue);
                    return -1;
                }

                queue = temp;
                capacity = new_capacity;
            }

            queue[tail] = (TileCoord){nx,ny};
            tail++;
        }
    }
    free(queue);
    return tail;
}

