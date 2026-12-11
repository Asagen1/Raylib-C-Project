#include <raylib.h>
#include <stdlib.h>
#include <math.h>


int main(void){
    // const int monitor = GetCurrentMonitor();
    // const int width = GetMonitorWidth(monitor);
    // const int height = GetMonitorHeight(monitor);
    
    const int height = 720;
    const int width = 1280;

    InitWindow(width, height, "hi");  

    Camera3D PlayerCamera = {
        (Vector3){0.0f, 2.0f, 0.0f}, //position
        (Vector3){0.0f, 0.0f, 0.0f}, //
        (Vector3){0.0f, 1.0f, 0.0f},
        (float)45.0f,
        (int)CAMERA_PERSPECTIVE
    };

    Vector3 floor = {0.0f, 0.0f, 0.0f};
    Vector2 floor2 = {10.0f, 10.0f};

    HideCursor();
    SetTargetFPS(60);

    Mesh cube_mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Model spinning_cube = LoadModelFromMesh(cube_mesh);

    while(!WindowShouldClose()){
        float time = GetTime();
        float rad = 5.0f;
        
        PlayerCamera.position.x = cosf(time) * rad;
        // PlayerCamera.position.y = sinf(time) * rad;
        PlayerCamera.position.z = sinf(time) * rad;
        PlayerCamera.target = (Vector3){0.0f, 0.0f, 0.0f};

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(PlayerCamera);
        DrawPlane(floor, floor2, RAYWHITE);
        DrawCubeV((Vector3){-2.0f, 0.5f, 0.0f}, (Vector3){1.0f, 1.0f, 1.0f}, RED);

        float spin_angle = time * 180.0f;
        Vector3 spin_pos = {0.0f, 0.5f, 0.0f};
        Vector3 spin_axis = {0.0f, 1.0f, 0.0f};
        DrawModelEx(spinning_cube, spin_pos, spin_axis, spin_angle, (Vector3){1.0f, 1.0f, 1.0f}, GREEN);

        // DrawCubeV((Vector3){0.0f, 0.5f, sinf(time) * rad}, (Vector3){1.0f, 1.0f, 1.0f}, PURPLE);

        DrawCubeV((Vector3){2.0f, 0.5f, 0.0f}, (Vector3){1.0f, 1.0f, 1.0f}, RED);
        EndMode3D();
        
        EndDrawing();
    }
    
    UnloadModel(spinning_cube);
    CloseWindow();

    return EXIT_SUCCESS;
}