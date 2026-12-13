#pragma once
#include "../cmake-build-release/_deps/raylib-src/src/raylib.h"

struct EnemyRenderingData {
    Shader shader;
    unsigned int vao;
    unsigned int quadVbo;
    unsigned int posVbo;
    unsigned int radiusVbo;
    unsigned int colorVbo;
    unsigned int activeVbo;
    int capacity;
};
