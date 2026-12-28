#ifndef TILE_H
#define TILE_H

#include "world.h"

bool damage_tile(World *world, int x, int y, float damage);
bool repair_tile(World *world, int x, int y, float amount);

bool tile_has_collision(const Tile *tile);

#endif
