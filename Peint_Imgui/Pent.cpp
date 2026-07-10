#include "Peint.h"
#include <string>

void DrawLineToEnemy(float x, float y)
{
    static int Calls = 0;
    Calls++;


    ImDrawList* draw = ImGui::GetBackgroundDrawList();

    ImVec2 display = ImGui::GetIO().DisplaySize;

    ImVec2 start(display.x * 0.5f, display.y);
    ImVec2 end(x, y);

    draw->AddLine(start, end, IM_COL32(255, 0, 0, 255), 2.0f);

    draw->AddText(ImVec2(20, 20), IM_COL32_WHITE,
        ("Calls: " + std::to_string(Calls)).c_str());
}