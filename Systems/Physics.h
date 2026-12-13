#pragma once

#include "../Data/PhysicsData.h"
#include "../Data/TestCollisionData.h"

namespace Physics {
    void Initialize(const PhysicsSolverConfig &config, SpatialGrid &grid);

    void DrawGridDebug(SpatialGrid &grid);

    void Update(const PhysicsSolverConfig& config, SpatialGrid& grid, TestCollisionData &data, float deltaTime);

    void Dispose(SpatialGrid &grid);
}
