#ifndef TILE_H
#define TILE_H

#include "world.h"
#include "player.h"

bool damage_tile(World *world, int x, int y, float damage);
bool repair_tile(World *world, int x, int y, float amount);

bool toggle_door(World *world, int x, int y, const Player *player);

bool tile_has_collision(const Tile *tile);
bool tile_is_airtight(const Tile *tile);

Color get_tile_colour(const Tile *tile);

#endif
