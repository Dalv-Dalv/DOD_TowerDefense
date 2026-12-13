#pragma once
#include "raylib.h"

struct TestCollisionData {
    int count = 0;
    Vector2* position = nullptr;
    Vector2* velocity = nullptr;
    float* radius = nullptr;
    bool* isActive = nullptr;
    Color* color = nullptr;
};
