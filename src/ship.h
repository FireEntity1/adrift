#ifndef SHIP_H
#define SHIP_H

#include "world.h"

typedef struct AtmosphereRegion {
    int id;
    int tile_count;
    bool exposed;
} AtmosphereRegion;

typedef struct Ship {
    AtmosphereRegion *regions;
    int region_count;
    int region_capacity;
} Ship;

AtmosphereRegion detect_atmosphere_region(const World *world, int x, int y, int region_id);

#endif