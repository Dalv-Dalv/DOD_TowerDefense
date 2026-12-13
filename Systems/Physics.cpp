#include "Physics.h"

#include <algorithm>

#include "raymath.h"
#include <cmath>
#include <cstring>

#include "../Data/PhysicsData.h"


namespace Physics {
    void Initialize(const PhysicsSolverConfig &config, SpatialGrid &grid) {
        grid.cellSize = config.largestRadius * 2;
        grid.maxPerCell = config.maxPerCell;

        grid.rows = (config.screenHeight + grid.cellSize - 1) / grid.cellSize;
        grid.cols = (config.screenWidth + grid.cellSize - 1) / grid.cellSize;

        grid.count = new int[grid.rows * grid.cols]();
        grid.objects = new int[grid.rows * grid.cols * grid.maxPerCell]();
    }

    static void ClearGrid(SpatialGrid &grid) {
        if (!grid.count) return;

        std::memset(grid.count, 0, grid.rows * grid.cols * sizeof(int));
    }

    static void PartitionObjects(const TestCollisionData &data, SpatialGrid &grid) {
        ClearGrid(grid);

        for (int i = 0; i < data.count; i++) {
            if (!data.isActive[i]) continue;
            Vector2 &pos = data.position[i];

            int rowIndex = std::clamp((int)(pos.y / grid.cellSize), 0, grid.rows - 1);
            int colIndex = std::clamp((int)(pos.x / grid.cellSize), 0, grid.cols - 1);

            int cellIndex = rowIndex * grid.cols + colIndex;

            if (grid.count[cellIndex] >= grid.maxPerCell) continue;

            grid.objects[cellIndex * grid.maxPerCell + grid.count[cellIndex]] = i;
            grid.count[cellIndex]++;
        }
    }

    static void UpdateMovement(const PhysicsSolverConfig &config, TestCollisionData &data, float deltaTime) {
        for (int i = 0; i < data.count; i++) {
            if (!data.isActive[i]) continue;

            // data.velocity[i].y += 350.0f * deltaTime;
            data.position[i] += data.velocity[i] * deltaTime;

            float r = data.radius[i];

            if (data.position[i].x - r < 0.0f) {
                data.position[i].x = r;
                data.velocity[i].x *= -1.0f;
            } else if (data.position[i].x + r > config.screenWidth) {
                data.position[i].x = config.screenWidth - r;
                data.velocity[i].x *= -1.0f;
            }

            if (data.position[i].y - r < 0.0f) {
                data.position[i].y = r;
                data.velocity[i].y *= -1.0f;
            } else if (data.position[i].y + r > config.screenHeight) {
                data.position[i].y = config.screenHeight - r;
                data.velocity[i].y *= -1.0f;
            }
        }
    }

    static void SolveCellCollisions(TestCollisionData &data, const SpatialGrid &grid, int thisCellIndex, int otherCellIndex) {
        constexpr float restitution = 0.99f;

        const int thisCount = grid.count[thisCellIndex];
        const int otherCount = grid.count[otherCellIndex];

        for (int i = 0; i < thisCount; i++) {
            const int thisDataIndex = grid.objects[thisCellIndex * grid.maxPerCell + i];
            if (!data.isActive[thisDataIndex]) continue;

            const float thisRadius = data.radius[thisDataIndex];
            Vector2 &thisPosition = data.position[thisDataIndex];

            for (int j = 0; j < otherCount; j++) {
                const int otherDataIndex = grid.objects[otherCellIndex * grid.maxPerCell + j];
                if (thisDataIndex == otherDataIndex || !data.isActive[otherDataIndex]) continue;

                const float otherRadius = data.radius[otherDataIndex];
                Vector2 &otherPosition = data.position[otherDataIndex];

                const Vector2 delta = otherPosition - thisPosition;
                const float rSum = thisRadius + otherRadius;
                const float distSqr = Vector2LengthSqr(delta);

                if (distSqr >= rSum * rSum) continue;

                const float dist = std::sqrt(distSqr);
                const Vector2 dir = dist > 0.0001f ? delta / dist : Vector2{ .x = 1.0f, .y = 0.0f };
                const Vector2 correction = dir * ((rSum - dist) * 0.5f);
                thisPosition -= correction;
                otherPosition += correction;

                Vector2 relativeVel = data.velocity[otherDataIndex] - data.velocity[thisDataIndex];
                float velAlongDir = Vector2DotProduct(relativeVel, dir);

                if (velAlongDir > 0.0f) continue;

                float impulse = -(1.0f + restitution) * velAlongDir * 0.5f;
                Vector2 impulseVec = dir * impulse;
                data.velocity[thisDataIndex] -= impulseVec;
                data.velocity[otherDataIndex] += impulseVec;
            }
        }
    }

    static void SolveCollisions(TestCollisionData &data, const SpatialGrid &grid) {
        for (int i = 0; i < grid.rows; i++) {
            for (int j = 0; j < grid.cols; j++) {
                const int thisCellIndex = i * grid.cols + j;
                if (grid.count[thisCellIndex] == 0) continue;

                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (i + di < 0 || i + di >= grid.rows || j + dj < 0 || j + dj >= grid.cols) continue;

                        const int otherCellIndex = (i + di) * grid.cols + (j + dj);
                        SolveCellCollisions(data, grid, thisCellIndex, otherCellIndex);
                    }
                }
            }
        }
    }

    void DrawGridDebug(SpatialGrid &grid) {
        int width = grid.cols * grid.cellSize;
        int height = grid.rows * grid.cellSize;

        if (grid.count) {
            for (int r = 0; r < grid.rows; ++r) {
                for (int c = 0; c < grid.cols; ++c) {
                    int cellIndex = r * grid.cols + c;
                    int itemCount = grid.count[cellIndex];

                    if (itemCount > 0) {
                        int x = c * grid.cellSize;
                        int y = r * grid.cellSize;

                        float fillRatio = static_cast<float>(itemCount) / grid.maxPerCell;
                        Color tint = Fade(SKYBLUE, 0.15f + 0.35f * fillRatio);

                        DrawRectangle(x, y, grid.cellSize, grid.cellSize, tint);

                        if (grid.cellSize >= 24) {
                            DrawText(TextFormat("%d", itemCount), x + 4, y + 4, 10, DARKBLUE);
                        }
                    }
                }
            }
        }

        Color lineColor = Fade(LIGHTGRAY, 0.5f);

        for (int r = 0; r <= grid.rows; ++r) {
            int y = r * grid.cellSize;
            DrawLine(0, y, width, y, lineColor);
        }

        for (int c = 0; c <= grid.cols; ++c) {
            int x = c * grid.cellSize;
            DrawLine(x, 0, x, height, lineColor);
        }
    }

    void Update(const PhysicsSolverConfig& config, SpatialGrid& grid, TestCollisionData &data, float deltaTime) {
        float substepDeltaTime = deltaTime / (float)config.nrSubsteps;

        for (int i = 0; i < config.nrSubsteps; i++) {
            UpdateMovement(config, data, substepDeltaTime);
            PartitionObjects(data, grid);
            SolveCollisions(data, grid);
        }
    }

    void Dispose(SpatialGrid &grid) {
        delete[] grid.objects;
        delete[] grid.count;
    }
}
