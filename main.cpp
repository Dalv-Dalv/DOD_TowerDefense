#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "Data/TestCollisionData.h"
#include "Systems/Physics.h"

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
    constexpr int screenWidth = 1200;
    constexpr int screenHeight = 800;

    constexpr int objCount = 4096;

    InitWindow(screenWidth, screenHeight, "DOD_TowerDefense");
    rlImGuiSetup(true);

    PhysicsSolverConfig physicsConfig {
        .screenWidth = screenWidth,
        .screenHeight = screenHeight,
        .largestRadius = 4,
        .maxPerCell = 20,
    };
    SpatialGrid physicsGrid;
    Physics::Initialize(physicsConfig, physicsGrid);

    TestCollisionData data {
        .count = objCount,
        .position = new Vector2[objCount],
        .velocity = new Vector2[objCount],
        .radius = new float[objCount],

        // TODO: .isStatic = new bool[objCount],

        .isActive = new bool[objCount],
        .color = new Color[objCount],
    };

    for (int i = 0; i < data.count; i++) {
        data.radius[i] = 4;

        data.position[i] = Vector2{
            .x = static_cast<float>(GetRandomValue(data.radius[i], screenWidth - data.radius[i])),
            .y = static_cast<float>(GetRandomValue(data.radius[i], screenHeight - data.radius[i]))
        };

        data.velocity[i] = Vector2{
            .x = static_cast<float>(GetRandomValue(-100, 100)),
            .y = static_cast<float>(GetRandomValue(-100, 100))
        };

        data.isActive[i] = true;

        data.color[i] = rainbowColor(i, data.count);
    }

    bool showGridDebug = false;
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        if (deltaTime > 0.2) continue;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Physics::Update(physicsConfig, physicsGrid,data, deltaTime);

        if (showGridDebug) {
            Physics::DrawGridDebug(physicsGrid);
        }

        for (int i = 0; i < data.count; i++) {
            DrawCircle(data.position[i].x, data.position[i].y, data.radius[i], data.color[i]);
        }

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

    delete[] data.position;
    delete[] data.velocity;
    delete[] data.radius;
    delete[] data.isActive;
    delete[] data.color;

    Physics::Dispose(physicsGrid);

    return 0;
}
