// vape_settings.h — Client Settings 面板（独立模块）
// 纯 ImDrawList 绘制 + ImGuiIO 输入，不创建 ImGui 窗口，可直接用于 Android 悬浮层。
#pragma once
#include "imgui.h"
#include "vape_data.h"
#include "vape_theme.h"
#include <vector>

namespace vapeui {

// 调用方负责加载字体；未提供时回落到 ImGui 默认字体。
struct Fonts {
    ImFont *label = nullptr; // 分区名 / 行标签
    ImFont *small = nullptr; // 数值、版本号
    float label_px = 9.0f;   // 已乘 ui_scale 的字号
    float row_px = 8.5f;
    float small_px = 7.0f;
};

struct RowState {
    float value = 0.0f; // Slider / Palette
    int index = 0;      // Dropdown
    bool flag = false;  // Toggle
    float hover = 0.0f; // 0..1 悬停动画
    float press = 0, shown_value = 0, change = 1;
    int shown_index = 0;
    float knob = 0.0f; // 0..1 开关滑块位置
};

struct SettingsState {
    int section = 6; // 默认 GUI Theme（对应截图）
    int hover_row = -1;
    int pressed_row = -1, hover_nav = -1;
    float nav_hovers[kSectionCount] = {}, nav_active[kSectionCount] = {};
    float nav_position = 6, section_alpha = 1, header_hover = 0;
    int drawn_section = 6;
    int active_row = -1; // 正在拖动的滑块
    float scroll = 0.0f;
    float scroll_target = 0.0f;

    bool dragging_panel = false;
    ImVec2 panel_pos = ImVec2(24.0f, 24.0f); // 屏幕像素坐标
    ImVec2 drag_anchor = ImVec2(0.0f, 0.0f);

    std::vector<RowState> rows; // 扁平存储：按 kSections 顺序
    bool initialized = false;
    bool prev_down = false;
    bool pointer_captured = false;

    void (*on_action)(int section, int row, void *user) = nullptr;
    void *user = nullptr;
};

void InitSettings(SettingsState &st);
void ResetSection(SettingsState &st, int section);

// 返回 true 表示本帧消费了输入（悬浮层应拦截底层触摸）
bool UpdateSettings(ImGuiIO &io, SettingsState &st, const Metrics &m, Lang lang = Lang::EN);

// 绘制整块面板；dl 建议用 GetBackgroundDrawList / GetForegroundDrawList
bool DrawSettings(ImDrawList *dl, const SettingsState &st, const Metrics &m, const Colors &c, const Fonts &f,
                  Lang lang = Lang::EN);

} // namespace vapeui
