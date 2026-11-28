#include "raylib.h"
#include "math.h"
#include "player.h"
#include "world.h"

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
        .position = {160,90},
        .speed = 60.0f
    };

    Camera2D camera = {0};
    camera.target = player.position;
    camera.offset = (Vector2){160.0f,90.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    World world = {
        .world = {
            {0,0,0,0,0,0,0,0},
            {0,0,0,0,0,0,0,0},
            {0,0,0,0,1,0,0,0},
            {0,0,0,0,0,0,0,0},
            {0,0,0,0,0,0,0,0},
            {0,0,0,0,0,0,0,0},
            {0,0,2,0,0,2,0,0},
            {0,0,0,0,0,0,0,0},
            }
    };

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

        ClearBackground(RAYWHITE);

        for (int y=0;y<WORLD_SIZE;y++) {
            for (int x=0; x<WORLD_SIZE;x++) {
                switch (world.world[y][x]) {
                    case TILE_FLOOR:
                        DrawRectangle(x*TILE_SIZE,y*TILE_SIZE,TILE_SIZE,TILE_SIZE, GRAY);
                        break;
                    case TILE_WALL:
                        DrawRectangle(x*TILE_SIZE,y*TILE_SIZE,TILE_SIZE,TILE_SIZE, LIGHTGRAY);
                        break;
                    case TILE_EMPTY:
                        break;
                }
            }
        }

        DrawText("adrift", 50, 50, 20, BLACK);
        drawPlayer(&player);

        EndMode2D();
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
