#pragma once


#include <cstdint>

struct Vector3
{
    float x, y, z;
};

struct Vector2
{
    float x, y;
};


inline float Screen_X, Screen_Y;

bool WorldToScreen(const Vector3& pos, const float matrix[16], int width, int height, Vector2& screen);

void Screen_h(Vector3 enemyPos, uint64_t ViewMatrix);