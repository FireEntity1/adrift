#ifndef TILE_H
#define TILE_H

#include "world.h"

bool damage_tile(World *world, int x, int y, float damage);
bool repair_tile(World *world, int x, int y, float amount);

#endif
