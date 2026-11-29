#include "raylib.h"
#include "math.h"
#include "player.h"
#include "world.h"
#include "interaction.h"
#include "building.h"
#include "ui.h"

// cmd to compile is ts:
// cmake --build build -j

Vector2 smooth_camera(Vector2 player_pos, Vector2 camera_pos, float speed, float dt) {
    float weight = 1.0f - expf(-speed*dt);
    float x = camera_pos.x + (player_pos.x - camera_pos.x)*weight;
    float y = camera_pos.y + (player_pos.y - camera_pos.y)*weight;
    return (Vector2){x,y};
}

int main(void) {
    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;

    const int GAME_WIDTH = 320;
    const int GAME_HEIGHT = 180;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "adrift");
    RenderTexture2D target = LoadRenderTexture(GAME_WIDTH, GAME_HEIGHT);
    SetWindowMinSize(GAME_WIDTH,GAME_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    SetTargetFPS(60);

    Player player = {
        .position = {90,55},
        .speed = 60.0f
    };

    Camera2D camera = {0};
    camera.target = player.position;
    camera.offset = (Vector2){160.0f,90.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    // World world = {
    //     .world = {
    //         {0,0,0,0,0,0,0,0},
    //         {0,0,0,0,0,0,0,0},
    //         {2,2,2,2,2,2,2,2},
    //         {2,1,1,1,1,1,1,2},
    //         {2,1,1,1,1,1,1,2},
    //         {2,1,1,1,1,1,1,2},
    //         {2,2,2,2,2,2,2,2},
    //         {0,0,0,0,0,0,0,0},
    //         }
    // };

    World world;

    if (!initWorld(&world)) {
        TraceLog(LOG_ERROR, "world no initialize :c");
        return 1;
    }
    generate_starting_vessel(&world);

    while (!WindowShouldClose()) {
        float scale = fminf(
            (float)GetScreenWidth()/GAME_WIDTH,
            (float)GetScreenHeight()/GAME_HEIGHT
        );

        float x_offset = (GetScreenWidth() - GAME_WIDTH*scale)/2;
        float y_offset = (GetScreenHeight() - GAME_HEIGHT*scale)/2;

        updatePlayer(&player, &world);

        camera.target = smooth_camera(player.position,camera.target, 5.0f, GetFrameTime());

        BeginTextureMode(target);
        BeginMode2D(camera);

        ClearBackground(BLACK);

        if (IsKeyDown(KEY_ONE)) active_tool = BUILD;
        if (IsKeyDown(KEY_ZERO)) active_tool = NONE;

        Vector2 mouse_pos = get_grid_mouse_position(scale,x_offset,y_offset,camera);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            switch (active_tool) {
                case 1:
                    if (!check_player_overlap(player.position,mouse_pos) == true && validate_distance(player.position,mouse_pos) == true) {
                        place_tile(
                            &world,
                            player,
                            mouse_pos.x,
                            mouse_pos.y,
                            active_tile
                        );
                    }
                    break;

                case 0:
                    break;
            }
        }

        if (!check_player_overlap(player.position,mouse_pos) == true) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && validate_distance(player.position,mouse_pos) == true) {
            
        };
        };

        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && validate_distance(player.position,mouse_pos) == true) {
            remove_tile(&world,
                player,
                mouse_pos.x,
                mouse_pos.y
            );
        };

        if (IsKeyPressed(KEY_DOWN)) {
            active_tile = (active_tile+1)%TILE_COUNT;
        }


        // for (int y=0;y<WORLD_SIZE;y++) {
        //     for (int x=0; x<WORLD_SIZE;x++) {
        //         Types type = world.world[y][x];
        //         DrawRectangle(
        //             x*TILE_SIZE,
        //             y*TILE_SIZE,
        //             TILE_SIZE,
        //             TILE_SIZE,
        //             tile_properties[type].colour
        //         );
        //     }
        // }

        for (int i = 0; i < world.chunk_count;i++) {
            Chunk chunk = world.chunks[i];
            for (int y = 0; y < CHUNK_SIZE;y++) {
                for (int x = 0; x < CHUNK_SIZE;x++) {
                    Types tile = chunk.tiles[y][x];
                    if (tile == TILE_EMPTY) continue;
                    int global_x = (chunk.chunk_x*CHUNK_SIZE) + x;
                    int global_y = (chunk.chunk_y*CHUNK_SIZE) + y;

                    int world_x = global_x * TILE_SIZE;
                    int world_y = global_y * TILE_SIZE;

                    DrawRectangle(
                        world_x,
                        world_y,
                        TILE_SIZE,
                        TILE_SIZE,
                        tile_properties[tile].colour
                    );
                }
            }
        }


        if (active_tool == 1) {
            if (validate_distance(player.position,get_grid_mouse_position(scale,x_offset,y_offset,camera)) == true) {
                DrawRectangleLines(
                    get_grid_mouse_position(scale,x_offset,y_offset,camera).x*TILE_SIZE,
                    get_grid_mouse_position(scale,x_offset,y_offset,camera).y*TILE_SIZE,
                    TILE_SIZE,
                    TILE_SIZE,
                    BLUE
                );
            }
        }

        DrawText("adrift", 50, 50, 20, BLACK);
        drawPlayer(&player);

        EndMode2D();

        update_ui(active_tool);

        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            target.texture,
            (Rectangle){0,0,GAME_WIDTH,-GAME_HEIGHT},
            (Rectangle){
                x_offset,
                y_offset,
                GAME_WIDTH * scale,
                GAME_HEIGHT * scale
            },
            (Vector2){0,0},
            0,
            WHITE
        );
        EndDrawing();
    }

    return 0;
}
