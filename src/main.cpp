#include "raylib.h"
#include "rlgl.h"

#include <stdint.h>

#include "vec.hpp"
// #include "voxel.hpp"
#include "worldStream.hpp"
#include "entities.hpp"

int renderDistance = 4;
int worldSize = 16;

int main(void) {
    Vector3 camOffset = {-500,500,500};
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "game");

    // world mainWorld = world(renderDistance,worldSize);
    worldStream mainWorld = worldStream(renderDistance,worldSize,worldSize/2);


    Camera camera = { 0 };
    camera.position = camOffset;
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    // camera.fovy = 80.0f;
    // camera.projection = CAMERA_ORTHOGRAPHIC;
    camera.fovy = 5.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    entity player = entity(0.3);
    
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        Vector3 movement = {0,0,0};
        if (IsKeyDown(KEY_E)) {
            camera.fovy -= 0.1;
        }
        if (IsKeyDown(KEY_Q)) {
            camera.fovy += 0.1;
        }

        if (IsKeyDown(KEY_W)) {
            movement.z -= 1;
            movement.x += 1;
        }
        if (IsKeyDown(KEY_S)) {
            movement.z += 1;
            movement.x -= 1;
        }
        if (IsKeyDown(KEY_A)) {
            movement.x -= 1;
            movement.z -= 1;
        }
        if (IsKeyDown(KEY_D)) {
            movement.x += 1;
            movement.z += 1;
        }
        movement = normalised(movement);
        if (IsKeyDown(KEY_SPACE)) {
            movement = vec3_mult(movement,2);
        }
        movement = vec3_mult(movement, player.speed);
        player.position = vec3_add(player.position, movement);

        camera.target = player.position;
        camera.position = vec3_add(player.position, camOffset);

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera);
                DrawCapsule(
                    player.position,
                    (Vector3){player.position.x,player.position.y+player.height,player.position.z},
                    2,
                    20,
                    20,
                    GREEN
                );
                mainWorld.render(player.position);
            EndMode3D();
            DrawFPS(0, 0);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}