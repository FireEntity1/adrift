#ifndef INTERACTION_H
#define INTERACTION_H

#include "stdbool.h"
#include "raylib.h"
#include "world.h"
#include "player.h"

#define RANGE 50.0f

Vector2 get_grid_mouse_position(float scale, float offset_x, float offset_y, Camera2D camera);
bool validate_distance(Vector2 player_pos, Vector2 mouse_tile);
bool check_player_overlap(Vector2 player_pos, Vector2 mouse_tile);
bool interact_with_tile(World *world, const Player *player, int x, int y);

#endif
