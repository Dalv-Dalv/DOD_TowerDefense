#pragma once

struct PhysicsSolverConfig {
    int nrSubsteps = 1;

    int screenWidth = 0;
    int screenHeight = 0;

    int largestRadius = 0;
    int maxPerCell = 0;
};

struct SpatialGrid {
    int rows = 0;
    int cols = 0;
    int cellSize = 0;
    int maxPerCell = 0;

    int* count = nullptr;
    int* objects = nullptr;
};