// 统一的轻量缓动：帧率无关、单调收敛，不改变控件的实际操作值。
#pragma once
#include "imgui.h"
#include <algorithm>
#include <cmath>
namespace vapeui {
inline float Ease(float current, float target, float dt, float response = 18.0f) {
    if (!std::isfinite(dt) || dt <= 0)
        return current;
    const float value = target + (current - target) * std::exp(-response * dt);
    return std::fabs(target - value) < 0.0001f ? target : value;
}
inline ImU32 FadeColor(ImU32 color, float alpha) {
    const auto a = (ImU32)(((color >> IM_COL32_A_SHIFT) & 255) * std::clamp(alpha, 0.0f, 1.0f) + 0.5f);
    return (color & ~IM_COL32_A_MASK) | (a << IM_COL32_A_SHIFT);
}
// 只处理该控件生成的顶点，纹理、裁剪和命中区域保持各自的坐标。
struct DrawTransition {
    ImDrawList *dl;
    int first;
    float alpha, dy;
    DrawTransition(ImDrawList *list, float opacity = 1, float offset_y = 0)
        : dl(list), first(list->VtxBuffer.Size), alpha(opacity), dy(offset_y) {}
    ~DrawTransition() {
        for (int i = first; i < dl->VtxBuffer.Size; ++i) {
            auto &v = dl->VtxBuffer[i];
            v.col = FadeColor(v.col, alpha);
            v.pos.y += dy;
        }
    }
};
} // namespace vapeui
