#define IMGUI_DEFINE_MATH_OPERATORS
#include <chrono>
#include <cmath>
#include <algorithm>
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
        case 0: return {.r = 255, .g = (unsigned char) t, .b = 0, .a = 255};
        case 1: return {.r = (unsigned char) q, .g = 255, .b = 0, .a = 255};
        case 2: return {.r = 0, .g = 255, .b = (unsigned char) t, .a = 255};
        case 3: return {.r = 0, .g = (unsigned char) q, .b = 255, .a = 255};
        case 4: return {.r = (unsigned char) t, .g = 0, .b = 255, .a = 255};
        default: return {.r = 255, .g = 0, .b = (unsigned char) q, .a = 255};
    }
}


int main() {
    constexpr int screenWidth = 1800;
    constexpr int screenHeight = 1000;

    constexpr int objCount = 30000;
    constexpr int objRadius = 2;

    constexpr int profilingTimepoints = 1000;


    bool enableProfilingRecording = true;
    double physicsTimePoints[profilingTimepoints] = {};
    double renderingTimePoints[profilingTimepoints] = {};
    int profilingIndex = 0;

    InitWindow(screenWidth, screenHeight, "DOD_TowerDefense");
    rlImGuiSetup(true);

    EnemyRenderingData enemyRenderData;
    Rendering::Initialize(enemyRenderData, objCount, "Assets/Shaders/Enemy.vs", "Assets/Shaders/Enemy.fs");

    PhysicsSolverConfig physicsConfig{
        .nrSubsteps = 1,
        .screenWidth = screenWidth,
        .screenHeight = screenHeight,
        .largestRadius = objRadius,
        .maxPerCell = 10,
    };
    SpatialGrid physicsGrid;
    Physics::Initialize(physicsConfig, physicsGrid);

    TestCollisionData enemyData{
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
    bool showProfiler = true;
    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        if (deltaTime > 0.2) continue;

        BeginDrawing();
        ClearBackground(RAYWHITE);


        auto t0 = std::chrono::steady_clock::now();
        Physics::Update(physicsConfig, physicsGrid, enemyData, deltaTime);
        auto t1 = std::chrono::steady_clock::now();

        if (enableProfilingRecording) {
            double physicsMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
            physicsTimePoints[profilingIndex] = physicsMs;
        }

        if (showGridDebug) {
            Physics::DrawGridDebug(physicsGrid);
        }

        t0 = std::chrono::steady_clock::now();
        Rendering::DrawEnemies(enemyRenderData, enemyData);
        t1 = std::chrono::steady_clock::now();

        double renderingMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (enableProfilingRecording) {
            renderingTimePoints[profilingIndex] = renderingMs;
            profilingIndex = (profilingIndex + 1) % profilingTimepoints;
        }

        rlImGuiBegin();
        ImGui::Begin("Debugs");
        ImGui::Text("FPS: %d", GetFPS());
        ImGui::Checkbox("Show Grid", &showGridDebug);
        if (ImGui::Button(showProfiler ? "Hide Profiler" : "Show Profiler")) {
            showProfiler = !showProfiler;
        }
        ImGui::End();

        if (showProfiler) {
            ImGui::Begin("Profiler");

            ImGui::Checkbox("Enable Profiling", &enableProfilingRecording);
            ImVec2 canvasPos = ImGui::GetCursorScreenPos();
            ImVec2 sizeAvailable = ImGui::GetContentRegionAvail();
            ImVec2 canvasMax = canvasPos + sizeAvailable;

            if (sizeAvailable.x > 50 && sizeAvailable.y > 50) {
                ImGui::InvisibleButton("##ProfilerGraph", sizeAvailable);
                bool isHovered = ImGui::IsItemHovered();

                ImDrawList *draw = ImGui::GetWindowDrawList();
                draw->AddRectFilled(canvasPos, canvasMax, IM_COL32(255, 255, 255, 30), 10);
                draw->AddRect(canvasPos, canvasMax, IM_COL32(90, 95, 105, 255), 10);
                draw->PushClipRect(canvasPos, canvasMax, true);

                double maxTime = 0.0001;
                for (int j = 0; j < profilingTimepoints; j++) {
                    int i = (profilingIndex + j) % profilingTimepoints;

                    const double time = renderingTimePoints[i] + physicsTimePoints[i];

                    maxTime = std::max(maxTime, time);
                }

                float stepX = sizeAvailable.x / (profilingTimepoints - 1);
                float baseY = canvasPos.y + sizeAvailable.y;

                ImVec2 prevRenderingPoint, prevPhysicsPoint;

                constexpr ImU32 renderFillCol = IM_COL32(121, 158, 14, 255);
                constexpr ImU32 physicsFillCol = IM_COL32(203, 112, 7, 255);

                ImDrawListFlags prevFlags = draw->Flags;
                draw->Flags &= ~ImDrawListFlags_AntiAliasedFill;
                for (int j = 0; j < profilingTimepoints; j++) {
                    int i = (profilingIndex + j) % profilingTimepoints;

                    double renderingHeight = (renderingTimePoints[i] / maxTime) * sizeAvailable.y;
                    double physicsHeight = ((renderingTimePoints[i] + physicsTimePoints[i]) / maxTime) * sizeAvailable.
                                           y;

                    float x = canvasPos.x + stepX * j;
                    ImVec2 renderingPoint(x, baseY - static_cast<float>(renderingHeight));
                    ImVec2 physicsPoint(x, baseY - static_cast<float>(physicsHeight));

                    if (j > 0) {
                        draw->AddQuadFilled(
                            ImVec2(prevRenderingPoint.x, baseY),
                            prevRenderingPoint,
                            renderingPoint,
                            ImVec2(renderingPoint.x, baseY),
                            renderFillCol
                        );

                        draw->AddQuadFilled(
                            prevRenderingPoint,
                            prevPhysicsPoint,
                            physicsPoint,
                            renderingPoint,
                            physicsFillCol
                        );
                    }

                    prevRenderingPoint = renderingPoint;
                    prevPhysicsPoint = physicsPoint;
                }
                draw->Flags = prevFlags;

                if (isHovered) {
                    ImVec2 mousePos = ImGui::GetMousePos();
                    float localX = mousePos.x - canvasPos.x;

                    int j = static_cast<int>(std::round((localX / sizeAvailable.x) * (profilingTimepoints - 1)));
                    j = std::clamp(j, 0, profilingTimepoints - 1);

                    int index = (profilingIndex + j) % profilingTimepoints;

                    double physicsMs = physicsTimePoints[index];
                    double renderingMs = renderingTimePoints[index];
                    double totalMs = physicsMs + renderingMs;

                    ImVec2 point(
                        canvasPos.x + stepX * j,
                        baseY - static_cast<float>((totalMs / maxTime) * sizeAvailable.y)
                    );

                    ImGui::SetTooltip("Total: %.2f ms\nPhysics: %.2f ms\nRender: %.2f ms", totalMs, physicsMs,
                                      renderingMs);
                    draw->AddLine(ImVec2(point.x, baseY), point, IM_COL32(255, 255, 255, 100), 1.0f);
                    draw->AddCircle(point, 6.0f, IM_COL32(255, 255, 255, 100), 16, 1);
                }

                draw->PopClipRect();
            }
            ImGui::End();
        }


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
