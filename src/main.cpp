#include "raylib.h"
#include "rlgl.h"

#include "camera_controls.h"

int main(void)
{
    InitWindow(800, 450, "raylib example - basic window");
    SetTargetFPS(60);

    unsigned int resolution = 128;

    Model terrain;
    Model skybox;

    {
        Mesh terrainMesh = GenMeshPlane(9,9,resolution,resolution);
        terrain = LoadModelFromMesh(terrainMesh);

        unsigned int size = 100;
        Mesh sky = GenMeshCube(size,size,size);
        skybox = LoadModelFromMesh(sky);
    }

    int envMap = MATERIAL_MAP_CUBEMAP;

    Shader skyboxShader = LoadShader(
        "assets/shaders/skybox.vs",
        "assets/shaders/skybox.fs"
    );

    skybox.materials[0].shader = skyboxShader;

    SetShaderValue(
        skyboxShader,
        GetShaderLocation(skyboxShader, "environmentMap"),
        &envMap,
        SHADER_UNIFORM_INT
    );

    Image panorama = LoadImage("assets/skys/evening.png");
    skybox.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture = LoadTextureCubemap(panorama, CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE);
    UnloadImage(panorama);

    Camera3D camera = { 0 };

    camera.position = { 4.0f, 4.0f, 4.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        UpdateCamera(camera);
        ClearBackground(WHITE);

        BeginMode3D(camera);

        rlDisableBackfaceCulling();
            DrawModel(skybox,{0},1,WHITE);
        rlEnableBackfaceCulling();

        DrawModel(terrain,{0.0, 0.0, 0.0},1,RED);

        EndMode3D();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}