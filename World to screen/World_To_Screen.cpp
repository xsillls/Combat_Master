#include "World_To_Screen.h"
#include "../Peint_Imgui/Peint.h"
#include <iostream>



bool WorldToScreen(const Vector3& pos, const float matrix[16], int width, int height, Vector2& screen)
{
    float clip_x = pos.x * matrix[0] + pos.y * matrix[4] + pos.z * matrix[8] + matrix[12];
    float clip_y = pos.x * matrix[1] + pos.y * matrix[5] + pos.z * matrix[9] + matrix[13];
    float clip_w = pos.x * matrix[3] + pos.y * matrix[7] + pos.z * matrix[11] + matrix[15];

    if (clip_w <= 0.001f)
        return false;

    float ndc_x = clip_x / clip_w;
    float ndc_y = clip_y / clip_w;

    screen.x = (ndc_x + 1.0f) * width * 0.5f;
    screen.y = (1.0f - ndc_y) * height * 0.5f;

    if (screen.x < 0 || screen.x > width)
        return false;

    if (screen.y < 0 || screen.y > height)
        return false;

    return true;
}

void Screen_h(Vector3 enemyPos, uint64_t ViewMatrix)
{
    float* matrix = reinterpret_cast<float*>(ViewMatrix);

    Vector2 screen;
    if (WorldToScreen(enemyPos, matrix, 3444, 1440, screen))
    {
        Screen_X = screen.x;
        Screen_Y = screen.y;
        // screen.x, screen.y
        //std::cout << screen.x << " " << screen.y << std::endl;
        //DrawLineToEnemy(screen.x, screen.y);
    };
}