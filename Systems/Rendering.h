#pragma once

#include "../Data/RenderData.h"
#include "../Data/TestCollisionData.h"

struct TestCollisionData;

namespace Rendering {
    void Initialize(EnemyRenderingData& renderData, int maxInstances, const char *vsPath, const char *fsPath);

    void DrawEnemies(const EnemyRenderingData &renderData, const TestCollisionData &enemyData);

    void Dispose(const EnemyRenderingData& renderData);
}
