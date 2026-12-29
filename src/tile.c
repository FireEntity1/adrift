#include "tile.h"
#include "math.h"
#include "raylib.h"
#include "stdlib.h"
#include "player.h"

bool damage_tile(World *world, int x, int y, float damage) {
    Tile *tile = get_tile_data(world, x, y);
    if (tile == NULL || tile->type == TILE_EMPTY) return false;

    if (damage <= 0) return false;

    if (!tile_properties[tile->type].destructible) {
        return false;
    }

    tile->health = fmaxf(0.0f, tile->health - damage);

    return true;
}

bool repair_tile(World *world, int x, int y, float amount) {
    Tile *tile = get_tile_data(world, x, y);
    if (tile == NULL || tile->type == TILE_EMPTY) return false;

    if (amount <= 0) return false;

    float max_health = tile_properties[tile->type].max_health;

    tile->health = fminf(max_health, tile->health + amount);

    return true;
}

bool tile_has_collision(const Tile *tile) {
    if (tile == NULL) return false;

    if (tile->type == TILE_DOOR) return tile->door_state == DOOR_CLOSED;

    return tile_properties[tile->type].has_collision;
}

bool toggle_door(World *world, int x, int y, const Player *player) {
    Tile *tile = get_tile_data(world, x, y);
    if (tile == NULL || tile->type != TILE_DOOR) return false;

    if (tile->door_state == DOOR_OPEN) {
        if (collidesWithTile(player->position,(Vector2){PLAYER_SIZE,PLAYER_SIZE},world,x,y)) {
            return false;
        }
    };

    tile->door_state = tile->door_state == DOOR_CLOSED;
    return true;
}

Color get_tile_colour(const Tile *tile) {
    switch (tile->type) {
        case TILE_DOOR:
            return tile->door_state == DOOR_OPEN ? DARKGREEN: ORANGE;
        default:
            return tile_properties[tile->type].colour;
    }
}

bool tile_is_airtight(const Tile *tile) {
    if (tile == NULL) return false;

    switch (tile->type) {
        case TILE_WALL:
            return true;
        case TILE_DOOR:
            return tile->door_state == DOOR_CLOSED;
        default:
            return false;
    }
}