#ifndef TILE_H
#define TILE_H

#include "world.h"

bool damage_tile(World *world, int x, int y, float damage);
bool repair_tile(World *world, int x, int y, float amount);

bool toggle_door(World *world, int x, int y);

bool tile_has_collision(const Tile *tile);

#endif
