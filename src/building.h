#ifndef BUILDING_H
#define BUILDING_H

#include "world.h"
#include "player.h"

extern Types active_tile;

bool can_place_tile(const World *world, Player player, int tile_x, int tile_y, Types type);

bool can_remove_tile(const World *world, Player player, int tile_x, int tile_y);

bool place_tile(World* world, Player player, int tile_x, int tile_y, Types tile_type);

bool remove_tile(World* world, Player player, int tile_x, int tile_y);

bool has_adjacent_tile(const World *world, int x, int y, Types required_type, bool diagonals);

#endif
