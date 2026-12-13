#include "Rendering.h"

#include "rlgl.h"
#include "raymath.h"

namespace Rendering {
    void Initialize(EnemyRenderingData &renderData, int maxInstances, const char *vsPath, const char *fsPath) {
        renderData.capacity = maxInstances;
        renderData.shader = LoadShader(vsPath, fsPath);

        static const float quadVertices[12] = {
            -1.0f, -1.0f,
            -1.0f,  1.0f,
             1.0f,  1.0f,
            -1.0f, -1.0f,
             1.0f,  1.0f,
             1.0f, -1.0f
        };

        renderData.vao = rlLoadVertexArray();
        rlEnableVertexArray(renderData.vao);

        renderData.quadVbo = rlLoadVertexBuffer(quadVertices, sizeof(quadVertices), false);
        rlEnableVertexBuffer(renderData.quadVbo);
        rlSetVertexAttribute(0, 2, RL_FLOAT, false, 0, 0);
        rlSetVertexAttributeDivisor(0, 0);
        rlEnableVertexAttribute(0);

        renderData.posVbo = rlLoadVertexBuffer(nullptr, maxInstances * sizeof(Vector2), true);
        rlEnableVertexBuffer(renderData.posVbo);
        rlSetVertexAttribute(1, 2, RL_FLOAT, false, 0, 0);
        rlSetVertexAttributeDivisor(1, 1);
        rlEnableVertexAttribute(1);

        renderData.radiusVbo = rlLoadVertexBuffer(nullptr, maxInstances * sizeof(float), true);
        rlEnableVertexBuffer(renderData.radiusVbo);
        rlSetVertexAttribute(2, 1, RL_FLOAT, false, 0, 0);
        rlSetVertexAttributeDivisor(2, 1);
        rlEnableVertexAttribute(2);

        renderData.colorVbo = rlLoadVertexBuffer(nullptr, maxInstances * sizeof(Color), true);
        rlEnableVertexBuffer(renderData.colorVbo);
        rlSetVertexAttribute(3, 4, RL_UNSIGNED_BYTE, true, 0, 0);
        rlSetVertexAttributeDivisor(3, 1);
        rlEnableVertexAttribute(3);

        renderData.activeVbo = rlLoadVertexBuffer(nullptr, maxInstances * sizeof(bool), true);
        rlEnableVertexBuffer(renderData.activeVbo);
        rlSetVertexAttribute(4, 1, RL_UNSIGNED_BYTE, true, 0, 0);
        rlSetVertexAttributeDivisor(4, 1);
        rlEnableVertexAttribute(4);

        rlDisableVertexBuffer();
        rlDisableVertexArray();
    }

    void DrawEnemies(const EnemyRenderingData &renderData, const TestCollisionData &enemyData) {
        const int drawCount = enemyData.count < renderData.capacity ? enemyData.count : renderData.capacity;
        if (drawCount <= 0) return;

        rlDrawRenderBatchActive();

        rlUpdateVertexBuffer(renderData.posVbo, enemyData.position, drawCount * sizeof(Vector2), 0);
        rlUpdateVertexBuffer(renderData.radiusVbo, enemyData.radius, drawCount * sizeof(float), 0);
        rlUpdateVertexBuffer(renderData.colorVbo, enemyData.color, drawCount * sizeof(Color), 0);
        rlUpdateVertexBuffer(renderData.activeVbo, enemyData.isActive, drawCount * sizeof(bool), 0);

        Matrix mvp = MatrixMultiply(
            MatrixMultiply(rlGetMatrixTransform(), rlGetMatrixModelview()),
            rlGetMatrixProjection()
        );

        rlEnableShader(renderData.shader.id);
        rlSetUniformMatrix(renderData.shader.locs[SHADER_LOC_MATRIX_MVP], mvp);

        rlEnableVertexArray(renderData.vao);
        rlDrawVertexArrayInstanced(0, 6, drawCount);

        rlDisableVertexArray();
        rlDisableShader();
    }

    void Dispose(const EnemyRenderingData &renderData) {
        rlUnloadVertexArray(renderData.vao);

        rlUnloadVertexBuffer(renderData.quadVbo);
        rlUnloadVertexBuffer(renderData.posVbo);
        rlUnloadVertexBuffer(renderData.radiusVbo);
        rlUnloadVertexBuffer(renderData.colorVbo);
        rlUnloadVertexBuffer(renderData.activeVbo);

        UnloadShader(renderData.shader);
    }
}
