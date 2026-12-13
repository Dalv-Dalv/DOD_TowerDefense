#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "Data/RenderData.h"
#include "Data/TestCollisionData.h"
#include "Systems/Physics.h"
#include "Systems/Rendering.h"

Color rainbowColor(int index, int totalCount) {
    if (totalCount <= 0)
        return {.r = 255, .g = 255, .b = 255, .a = 255};

    float hue = static_cast<float>((index % totalCount + totalCount) % totalCount) / totalCount;

    float h = hue * 6.0f;
    int sector = static_cast<int>(h);
    float f = h - sector;

    float q = 255.0f * (1.0f - f);
    float t = 255.0f * f;

    switch (sector % 6) {
        case 0: return {.r = 255, .g = (unsigned char)t, .b = 0, .a = 255};
        case 1: return {.r = (unsigned char)q, .g = 255, .b = 0, .a = 255};
        case 2: return {.r = 0, .g = 255, .b = (unsigned char)t, .a = 255};
        case 3: return {.r = 0, .g = (unsigned char)q, .b = 255, .a = 255};
        case 4: return {.r = (unsigned char)t, .g = 0, .b = 255, .a = 255};
        default: return {.r = 255, .g = 0, .b = (unsigned char)q, .a = 255};
    }
}


int main() {
    constexpr int screenWidth = 1800;
    constexpr int screenHeight = 1000;

    constexpr int objCount = 4000;
    constexpr int objRadius = 3;

    InitWindow(screenWidth, screenHeight, "DOD_TowerDefense");
    rlImGuiSetup(true);

    EnemyRenderingData enemyRenderData;
    Rendering::Initialize(enemyRenderData, objCount, "Assets/Shaders/Enemy.vs", "Assets/Shaders/Enemy.fs");

    PhysicsSolverConfig physicsConfig {
        .nrSubsteps = 1,
        .screenWidth = screenWidth,
        .screenHeight = screenHeight,
        .largestRadius = objRadius,
        .maxPerCell = 10,
    };
    SpatialGrid physicsGrid;
    Physics::Initialize(physicsConfig, physicsGrid);

    TestCollisionData enemyData {
        .count = objCount,
        .position = new Vector2[objCount],
        .velocity = new Vector2[objCount],
        .radius = new float[objCount],

        // TODO: .isStatic = new bool[objCount],

        .isActive = new bool[objCount],
        .color = new Color[objCount],
    };

    for (int i = 0; i < enemyData.count; i++) {
        enemyData.radius[i] = objRadius;

        enemyData.position[i] = Vector2{
            .x = static_cast<float>(GetRandomValue(enemyData.radius[i], screenWidth - enemyData.radius[i])),
            .y = static_cast<float>(GetRandomValue(enemyData.radius[i], screenHeight - enemyData.radius[i]))
        };

        enemyData.velocity[i] = Vector2{
            .x = static_cast<float>(GetRandomValue(-100, 100)),
            .y = static_cast<float>(GetRandomValue(-100, 100))
        };

        enemyData.isActive[i] = true;

        enemyData.color[i] = rainbowColor(i, enemyData.count);
    }

    bool showGridDebug = false;
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        if (deltaTime > 0.2) continue;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Physics::Update(physicsConfig, physicsGrid,enemyData, deltaTime);

        if (showGridDebug) {
            Physics::DrawGridDebug(physicsGrid);
        }

        Rendering::DrawEnemies(enemyRenderData, enemyData);

        rlImGuiBegin();
        ImGui::Begin("Debugs");
        ImGui::Text("FPS: %d", GetFPS());
        ImGui::Checkbox("Show Grid", &showGridDebug);
        ImGui::End();
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    delete[] enemyData.position;
    delete[] enemyData.velocity;
    delete[] enemyData.radius;
    delete[] enemyData.isActive;
    delete[] enemyData.color;

    Physics::Dispose(physicsGrid);
    Rendering::Dispose(enemyRenderData);

    return 0;
}
