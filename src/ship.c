#include "ship.h"
#include "world.h"
#include "tile.h"
#include "stdlib.h"

AtmosphereRegion detect_atmosphere_region(const World *world, int x, int y, int region_id) {
    int capacity = 64;
    int head = 0;
    int tail = 1;

    TileCoord *queue = malloc(capacity*sizeof(TileCoord));

    AtmosphereRegion region = {
        .id = region_id,
        .tile_count = 0,
        .exposed = false
    };

    if (queue == NULL) return region;

    Tile* first = get_tile_data(world, queue[0].x,queue[0].y);

    if (first == NULL || first->type == TILE_EMPTY || tile_is_airtight(first) || first->region_id != -1) return (AtmosphereRegion){-1,0,false};

    queue[0] = (TileCoord){x,y};


    if (first->region_id != -1) return region;

    first->region_id = region_id;

    while (head < tail) {

        TileCoord current = queue[head];

        head++;
        region.tile_count++;

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dir_offsets[i].x;
            int ny = current.y + dir_offsets[i].y;
            Tile *neighbour = get_tile_data(world, nx, ny);
            if (neighbour == NULL || neighbour == TILE_EMPTY) {region.exposed = true; continue;}
            if (tile_is_airtight(neighbour)) continue;
            if (neighbour->region_id != -1) continue;

            if (tail >= capacity) {
                int new_capacity = capacity*2;

                TileCoord *temp = realloc(queue,new_capacity*sizeof(TileCoord));
                if (temp == NULL) {
                    free(queue);
                    return (AtmosphereRegion){-1,0,false};
                }

                queue = temp;
                capacity = new_capacity;
            }

            neighbour->region_id = region_id;
            queue[tail] = (TileCoord){nx,ny};
            tail++;
        }
    }
    free(queue);
    return region;
}