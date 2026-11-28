// vape_ui.h — ClickGUI 公共接口：菜单、分类面板、模块行、模块列表
// 结构 分类面板（面板）与 模块行（行，110×20）。
#pragma once
#include "imgui.h"
#include "vape_data.h"
#include "vape_settings.h"
#include "vape_theme.h"
#include "vape_values.h"
#include <string>
#include <vector>

namespace vapeui {

struct ValueState {
    bool b = false;
    float f = 0.0f;
    int i = 0;
    float hover = 0, press = 0, toggle = 0, shown_value = 0, change = 1;
    int shown_index = 0;
};

struct ModuleState {
    bool on = false;
    ImU32 gui_color = 0;          // 0 = 用强调色；对应 Mod.guiColor（逐模块可配）
    const char *suffix = nullptr; // 对应 Mod.getSuffix()，如 "82%"
    float hover = 0, press = 0, expand = 0;
    float anim = 0.0f;     // 0..1 启用渐变
    bool expanded = false; // 对应 行展开逻辑
    int val_base = 0;      // 在 UiState::values 中的起点
    int val_count = 0;
    float tgui_alpha = 0.0f; // TextGUI 淡入淡出（对应 列表行状态 的 alpha）
};

// 真实图标（由仓库 PNG 转换）；tex 由调用方上传后填入，0 表示回退到几何图形
struct Icons {
    ImTextureID logo = 0, v4 = 0;
    ImTextureID cat[5] = {0, 0, 0, 0, 0};
    float logo_h = 6.0f, v4_h = 6.0f, cat_px = 11.0f;
};

// 一个可拖动分类面板
struct PanelState {
    ImVec2 pos = ImVec2(0, 0);
    bool open = false;
    bool collapsed = false; // 对应 折叠面板：右键头部折叠
    float collapse = 1.0f;  // 0..1 折叠动画（1=展开）
    bool dragging = false;
    ImVec2 drag_anchor = ImVec2(0, 0);
    float scroll = 0.0f;
    float scroll_target = 0.0f;
    float appearance = 0, header_hover = 0, header_press = 0, scrollbar = 0;
};

struct UiState {
    ImVec2 nav_pos = ImVec2(0, 0);
    bool nav_dragging = false;
    ImVec2 nav_drag_anchor = ImVec2(0, 0);
    int nav_hover = -1;
    float nav_hovers[12] = {}, nav_presses[12] = {}, nav_active[kCategoryCount] = {};
    float language_hover = 0, language_press = 0, language_change = 1;
    Lang shown_lang = Lang::EN;
    int active_module = -1, active_value = -1, active_nav = -1, hover_value = -1;
    float popup_alpha = 0, popup_selection = 0;
    int popup_draw_cat = -1, popup_draw_row = -1, popup_draw_value = -1, popup_hover = -1;
    std::vector<float> popup_hovers;

    PanelState panels[kCategoryCount];
    std::vector<ModuleState> modules; // 扁平存储，按 kCategories 顺序
    std::vector<ValueState> values;   // 扁平存储，按 module 的 val_base 索引
    int order[kCategoryCount] = {0};  // 层序：末尾最前
    int drag_panel = -1;
    int hover_panel = -1;
    int hover_row = -1;

    // Mode 值下拉弹层（DropdownSelect 的 popup）
    int popup_cat = -1, popup_row = -1, popup_value = -1;
    ImVec2 popup_rect_a = ImVec2(0, 0), popup_rect_b = ImVec2(0, 0);
    bool drag_value = false;

    Lang lang = Lang::EN; // 中英切换（菜单头部 EN/中 按钮）

    // TextGUI 模块列表 HUD（模块列表）
    bool show_textgui = false;
    float textgui_scale = 1.0f;               // 列表配置.scale
    bool textgui_shadow = true;               // 列表配置.shadow
    bool textgui_click_disable = false;       // 列表配置.clickDisable
    int textgui_sort = 1;                     // 0 分类顺序 / 1 Alphabetical / 2 Length
    std::vector<const char *> textgui_hidden; // 列表配置.hiddenModules

    bool show_settings = false; // 叠加 Client Settings 面板
    SettingsState settings;

    bool initialized = false;
    bool prev_down = false;
    bool prev_right = false;
    bool visible = true;  // 仅主菜单与分类面板；show_textgui 独立控制列表
    float menu_visibility = 1.0f; // 主界面显隐动画进度，独立于逻辑可见性与 HUD
    int input_owner = -1; // -1 无捕获；分类索引或内部负值标记输入归属
    int drag_value_cat = -1, drag_value_row = -1, drag_value_index = -1;

    void (*on_module_toggle)(int category, int row, bool on, void *user) = nullptr;
    void *user = nullptr;
};

void InitState(UiState &st, const Metrics &m = Metrics{});
// 主界面以 200ms 缓动显隐；隐藏时立即取消菜单手势，保留布局与独立功能列表。
void SetVisible(UiState &st, bool visible);

// 把本库用到的全部字符（含中文）加入字形范围构建器。
// 调用方在 AddFontFromFileTTF 之前用它构建 GlyphRanges，避免整块 CJK 字形集（4096² 贴图）。
void CollectGlyphs(ImFontGlyphRangesBuilder &builder);

// 返回 true 表示本帧吃掉了输入
// fonts 用于 Length 排序的精确文本宽度测量（源码 TextGuiModuleComparator 用渲染宽度）
bool Update(ImGuiIO &io, UiState &st, const Metrics &m, const Fonts &fonts = Fonts{});

bool Draw(ImDrawList *dl, const UiState &st, const Metrics &m, const Colors &c, const Fonts &f,
          const Icons &icons = Icons{});

// 交互区域（屏幕像素）：菜单、分类面板、值弹层、设置页和可点击 HUD。
// 用途：PA 的 TouchHelperA 只有在「按下点落在已注册窗口内」时才把触摸转发给 ImGui。
struct Rect {
    float x, y, w, h;
};
int GetInteractionRegions(const UiState &st, const Metrics &m, Rect *out, int max_count,
                          const Fonts &fonts = Fonts{});

// ── TextGUI 辅助 API ────────────────────────────────────────────────────
// 按英文名查模块状态（用于注入后缀、外部改开关）
ModuleState *FindModule(UiState &st, const char *name);
// 注入运行时后缀（对应 Mod.getSuffix()），传 nullptr 清除
void SetModuleSuffix(UiState &st, const char *name, const char *suffix);
// 加入 / 移出 TextGUI 黑名单（对应 列表配置.hiddenModules）
void HideInTextGui(UiState &st, const char *name, bool hide);
// 取当前 TextGUI 显示顺序（英文名指针数组），返回条目数；用于测试或外部绘制
int GetTextGuiModules(const UiState &st, const Metrics &m, const Fonts &fonts, const char **out,
                      int max_count);

} // namespace vapeui
