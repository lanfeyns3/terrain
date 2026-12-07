
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"

#include "camera_controls.h"

struct SunLight
{
    Vector3 position;
    Vector3 direction;
};

int main(void)
{
    InitWindow(800, 450, "Terrain - Directional Sun Lighting");
    SetTargetFPS(60);

    unsigned int resolution = 128;

    Mesh terrainMesh = GenMeshPlane(
        9.0f,
        9.0f,
        resolution,
        resolution
    );

    Model terrain = LoadModelFromMesh(terrainMesh);

    unsigned int skyboxSize = 100;

    Mesh skyMesh = GenMeshCube(
        skyboxSize,
        skyboxSize,
        skyboxSize
    );

    Model skybox = LoadModelFromMesh(skyMesh);

    Shader skyboxShader = LoadShader(
        "assets/shaders/skybox.vs",
        "assets/shaders/skybox.fs"
    );

    skybox.materials[0].shader = skyboxShader;

    int envMap = MATERIAL_MAP_CUBEMAP;

    SetShaderValue(
        skyboxShader,
        GetShaderLocation(skyboxShader, "environmentMap"),
        &envMap,
        SHADER_UNIFORM_INT
    );

    Image panorama = LoadImage(
        "assets/skys/evening.png"
    );

    skybox.materials[0].maps[MATERIAL_MAP_CUBEMAP].texture =
        LoadTextureCubemap(
            panorama,
            CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE
        );

    UnloadImage(panorama);

    Shader terrainShader = LoadShader(
        "assets/shaders/terrain.vs",
        "assets/shaders/terrain.fs"
    );

    terrain.materials[0].shader = terrainShader;

    int sunPositionLoc = GetShaderLocation(
        terrainShader,
        "sunPosition"
    );

    int sunRotationLoc = GetShaderLocation(
        terrainShader,
        "sunRotation"
    );

    int cameraPositionLoc = GetShaderLocation(
        terrainShader,
        "cameraPos"
    );

    int modelMatrixLoc = GetShaderLocation(
        terrainShader,
        "matModel"
    );

    SunLight sun = { 0 };

    sun.position = {
        10.0f,
        15.0f,
        11.0f
    };

    sun.direction = Vector3Normalize(
        Vector3Subtract(
            Vector3Zero(),
            sun.position
        )
    );

    Camera3D camera = { 0 };

    camera.position = {
        4.0f,
        4.0f,
        4.0f
    };

    camera.target = {
        0.0f,
        0.0f,
        0.0f
    };

    camera.up = {
        0.0f,
        1.0f,
        0.0f
    };

    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Matrix modelMatrix = MatrixIdentity();

    SetShaderValueMatrix(
        terrainShader,
        modelMatrixLoc,
        modelMatrix
    );

    while (!WindowShouldClose())
    {
        UpdateCamera(camera);

        SetShaderValue(
            terrainShader,
            sunPositionLoc,
            &sun.position,
            SHADER_UNIFORM_VEC3
        );

        SetShaderValue(
            terrainShader,
            sunRotationLoc,
            &sun.direction,
            SHADER_UNIFORM_VEC3
        );

        SetShaderValue(
            terrainShader,
            cameraPositionLoc,
            &camera.position,
            SHADER_UNIFORM_VEC3
        );

        BeginDrawing();

        ClearBackground(WHITE);

        BeginMode3D(camera);

            rlDisableBackfaceCulling();

            DrawModel(
                skybox,
                Vector3Zero(),
                1.0f,
                WHITE
            );

            rlEnableBackfaceCulling();

            DrawModel(
                terrain,
                Vector3Zero(),
                1.0f,
                WHITE
            );

        EndMode3D();

        DrawFPS(10, 10);

        EndDrawing();
    }

    UnloadShader(terrainShader);
    UnloadShader(skyboxShader);

    UnloadModel(terrain);
    UnloadModel(skybox);

    CloseWindow();

    return 0;
}
