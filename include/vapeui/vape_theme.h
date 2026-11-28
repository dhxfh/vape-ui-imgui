// vape_theme.h — 配色与度量 token
// 所有数值均取自 gg/vape/ui/theme/ThemeColors.java 与各控件源码，注释标注来源字段。
#pragma once
#include "imgui.h"

namespace vapeui {

// 界面语言：EN 用源码英文串，ZH 用 tools/gen_data.py 生成的中文串
enum class Lang : unsigned char { EN = 0, ZH = 1 };

inline const char *Name(const char *en, const char *zh, Lang lang) {
    return (lang == Lang::ZH && zh && *zh) ? zh : en;
}

// ── 配色 ────────────────────────────────────────────────────────────────
// 字段名对应 ThemeColors 的混淆字段名，括号内为原始 RGB。
struct Colors {
    ImU32 panel = IM_COL32(26, 25, 26, 255);          // i  #1A191A
    ImU32 header = IM_COL32(37, 36, 38, 255);         // H  #252426
    ImU32 nav_active = IM_COL32(31, 30, 31, 255);     // m  #1F1E1F
    ImU32 row_hover = IM_COL32(46, 45, 47, 255);      // ENABLED_BACKGROUND_END #2E2D2F
    ImU32 line = IM_COL32(255, 255, 255, 22);         // s  white@22
    ImU32 line_soft = IM_COL32(255, 255, 255, 12);    // M  white@15 取低一档
    ImU32 text = IM_COL32(209, 209, 209, 255);        // A  #D1D1D1
    ImU32 text_dim = IM_COL32(163, 163, 163, 255);    // Z  #A3A3A3
    ImU32 text_faint = IM_COL32(89, 88, 89, 255);     // h  #595859
    ImU32 accent = IM_COL32(6, 161, 126, 255);        // B  #06A17E
    ImU32 danger = IM_COL32(250, 50, 56, 255);        // d  #FA3238
    ImU32 track_off = IM_COL32(54, 53, 54, 255);      // K  #363536
    ImU32 track_hover = IM_COL32(122, 122, 122, 255); // W  #7A7A7A
    ImU32 knob = IM_COL32(255, 255, 255, 255);
    ImU32 shadow = IM_COL32(0, 0, 0, 152);      // u  black@152
    ImU32 value_bg = IM_COL32(20, 20, 20, 255); // r  #141414（展开值行底色）

    // 强状态对比：亮底配深色字，关闭项保留可读的灰字与轮廓。
    ImU32 module_on = IM_COL32(10, 184, 138, 255);
    ImU32 module_on_text = IM_COL32(3, 27, 20, 255);
    ImU32 module_off_text = IM_COL32(190, 196, 202, 255);
    ImU32 nav_open = IM_COL32(17, 66, 54, 255);
    ImU32 state_mark = IM_COL32(116, 255, 214, 255);
    ImU32 state_outline = IM_COL32(92, 95, 101, 255);

    // GUI Theme 彩虹滑条：设置数据ColorValueEditorComponent.paletteSlider 的 7 个 Color
    ImU32 palette[7] = {
        IM_COL32(250, 50, 56, 255),  // #FA3238
        IM_COL32(242, 99, 33, 255),  // #F26321
        IM_COL32(252, 179, 22, 255), // #FCB316
        IM_COL32(5, 134, 105, 255),  // ThemeColors.B #068669
        IM_COL32(47, 122, 229, 255), // #2F7AE5
        IM_COL32(126, 84, 217, 255), // #7E54D9
        IM_COL32(232, 96, 152, 255)  // #E86098
    };
};

// ── 度量 ────────────────────────────────────────────────────────────────
// 逻辑单位沿用 Minecraft GUI 单位，ui_scale 按设备密度放大。
struct Metrics {
    float ui_scale = 1.0f; // 手机建议 2.0 ~ 3.0

    float nav_w = 110.0f;     // 设置面板SectionLabelComponent.x() = 110
    float nav_item_h = 20.0f; // 同上 C() = 20
    float content_w = 110.0f; // 控件 A() = 110
    float header_h = 20.0f; // 头部条，与导航项同高（源码 面板头部 未导出常量）
    float panel_h = 238.0f; // 设置面板.y(238.0)

    float row_toggle_h = 15.0f; // 开关控件.C() = 15
    float row_slider_h = 25.0f; // 滑条控件 = 25
    float row_plain_h = 15.0f;  // Dropdown / Action
    float pad_x = 5.0f;         // 分区标签文字 x 偏移 = 5
    float pad_y = 3.0f;

    float toggle_w = 12.5f; // GuiRenderPrimitives.j(..., 12.5, 7.0, color)
    float toggle_h = 7.0f;
    float toggle_knob_r = 2.0f; // V(..., 4.0, ...) 取直径 4 → 半径 2
    float toggle_right = 15.0f; // switchX = A() - 10 - switchOffset(5)

    float slider_track_h = 1.5f;
    float slider_knob_r = 2.5f;

    // 分类面板（分类面板）与主菜单
    float nav_panel_w = 110.0f; // 菜单面板宽 = 菜单项.x()
    float mod_panel_w = 110.0f; // 行宽 110 + 左右各 5 边距
    float mod_row_h = 20.0f;    // 模块行.C() = 20
    float panel_header_h = 20.0f;
    float panel_gap = 10.0f;

    float radius = 2.0f; // 面板圆角，源码 drawRect(..., 2.0f, 1.0f)
    float border = 1.0f;

    float touch_slop = 0.0f; // 触摸命中扩展（逻辑单位 * ui_scale），桌面端 0，手机建议 3
    float font_label = 0.9f; // 分区标签 getFontRenderer(0.9)
    float font_row = 0.85f;
    float font_small = 0.7f;  // 版本号 SmoothFontRenderer E(0.7, false)
    float font_px_row = 8.5f; // 逻辑字号（未乘 ui_scale），TextGUI 与行文本共用
    float font_px_small = 7.0f;
};

inline float Scaled(float v, const Metrics &m) { return v * m.ui_scale; }

inline ImVec2 PanelSize(const Metrics &m) {
    return ImVec2(Scaled(m.nav_w + m.content_w, m), Scaled(m.panel_h, m));
}

} // namespace vapeui
