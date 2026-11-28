// vape_settings.cpp — 设置页（7 个分区：开关 / 滑条 / 下拉 / 动作 / 彩虹条）
//
// 布局：导航列 110，内容列 110，导航项 20，开关行 15，滑块行 25，开关轨道 12.5×7。
#include "vapeui/vape_settings.h"
#include "vapeui/vape_animation.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace vapeui {
namespace {

inline ImVec2 V2(float x, float y) { return ImVec2(x, y); }

// ImLerp 属于 imgui_internal.h，公共接口不导出，这里自实现
inline ImU32 LerpCol(ImU32 a, ImU32 b, float t) {
    const ImVec4 ca = ImGui::ColorConvertU32ToFloat4(a);
    const ImVec4 cb = ImGui::ColorConvertU32ToFloat4(b);
    return ImGui::ColorConvertFloat4ToU32(ImVec4(ca.x + (cb.x - ca.x) * t, ca.y + (cb.y - ca.y) * t,
                                                 ca.z + (cb.z - ca.z) * t, ca.w + (cb.w - ca.w) * t));
}

inline void AddRectFilledR(ImDrawList *dl, ImVec2 a, ImVec2 b, ImU32 col, float r) {
    dl->AddRectFilled(a, b, col, r);
}

// 逐段线性插值的彩虹渐变（paletteSlider 的 7 个色标）
void DrawPaletteGradient(ImDrawList *dl, ImVec2 a, ImVec2 b, const ImU32 *stops, int stop_count, float r) {
    if (stop_count < 2)
        return;
    const int seg = 24;
    const float w = b.x - a.x;
    const float step = w / (float)((stop_count - 1) * seg);
    int i = 0;
    for (int s = 0; s < stop_count - 1; ++s) {
        for (int k = 0; k < seg; ++k, ++i) {
            const float t = (float)k / (float)seg;
            const ImU32 c = LerpCol(stops[s], stops[s + 1], t);
            const float x0 = a.x + step * (float)i;
            dl->AddRectFilled(V2(x0, a.y), V2(x0 + step + 0.5f, b.y), c, (k == 0 || s == 0) ? r : 0.0f);
        }
    }
}

struct TextFont {
    ImFont *font;
    float size;
};

inline ImVec2 Measure(const TextFont &tf, const char *text) {
    if (!text || !*text)
        return ImVec2(0, 0);
    if (tf.font)
        return tf.font->CalcTextSizeA(tf.size, FLT_MAX, 0.0f, text);
    return ImGui::GetFont()->CalcTextSizeA(tf.size, FLT_MAX, 0.0f, text);
}

inline void Text(ImDrawList *dl, const TextFont &tf, ImVec2 pos, ImU32 col, const char *text) {
    if (!text || !*text)
        return;
    if (tf.font)
        dl->AddText(tf.font, tf.size, pos, col, text);
    else
        dl->AddText(ImGui::GetFont(), tf.size, pos, col, text);
}

inline bool InRect(ImVec2 p, ImVec2 a, ImVec2 b) {
    return p.x >= a.x && p.x < b.x && p.y >= a.y && p.y < b.y;
}

// 行在内容区的起始 y（逻辑单位，未加 origin）
float RowTop(int section, int row, const Metrics &m) {
    float y = 0.0f;
    for (int i = 0; i < row; ++i)
        y += RowHeight(kSections[section].rows[i].kind, m);
    return y;
}

float ContentHeight(int section, const Metrics &m) {
    float h = 0.0f;
    for (int i = 0; i < kSections[section].count; ++i)
        h += RowHeight(kSections[section].rows[i].kind, m);
    return h;
}

// 行矩形（屏幕像素）
void RowRect(const SettingsState &st, int section, int row, const Metrics &m, ImVec2 p0, ImVec2 *out_a,
             ImVec2 *out_b) {
    const float s = m.ui_scale;
    const float nav_w = m.nav_w * s;
    const float top = p0.y + m.header_h * s;
    const float y0 = top + (RowTop(section, row, m) - st.scroll + m.pad_y) * s;
    const float h = RowHeight(kSections[section].rows[row].kind, m) * s;
    out_a->x = p0.x + nav_w;
    out_a->y = y0;
    out_b->x = p0.x + (m.nav_w + m.content_w) * s;
    out_b->y = y0 + h;
}

int RowAtY(const SettingsState &st, int section, const Metrics &m, ImVec2 p0, float y) {
    for (int i = 0; i < kSections[section].count; ++i) {
        ImVec2 a, b;
        RowRect(st, section, i, m, p0, &a, &b);
        if (y >= a.y && y <= b.y)
            return i;
    }
    return -1;
}

} // namespace

// ── 状态 ────────────────────────────────────────────────────────────────
void InitSettings(SettingsState &st) {
    if (st.initialized)
        return;
    st.rows.clear();
    for (int s = 0; s < kSectionCount; ++s) {
        for (int r = 0; r < kSections[s].count; ++r) {
            const Row &row = kSections[s].rows[r];
            RowState rs;
            rs.value = row.vdef;
            rs.index = row.idef;
            rs.flag = row.bdef;
            rs.knob = row.bdef ? 1.0f : 0.0f;
            rs.shown_value = row.vdef;
            rs.shown_index = row.idef;
            st.rows.push_back(rs);
        }
    }
    st.nav_position = (float)st.section;
    st.drawn_section = st.section;
    for (int i = 0; i < kSectionCount; ++i)
        st.nav_active[i] = i == st.section ? 1.0f : 0.0f;
    st.initialized = true;
}

void ResetSection(SettingsState &st, int section) {
    InitSettings(st);
    if (section < 0 || section >= kSectionCount)
        return;
    int base = 0;
    for (int s = 0; s < section; ++s)
        base += kSections[s].count;
    for (int r = 0; r < kSections[section].count; ++r) {
        const Row &row = kSections[section].rows[r];
        RowState &rs = st.rows[base + r];
        rs.value = row.vdef;
        rs.index = row.idef;
        rs.flag = row.bdef;
    }
}

namespace {

int RowBase(int section) {
    int base = 0;
    for (int s = 0; s < section; ++s)
        base += kSections[s].count;
    return base;
}

} // namespace

// ── 输入 ────────────────────────────────────────────────────────────────
bool UpdateSettings(ImGuiIO &io, SettingsState &st, const Metrics &m, Lang lang) {
    (void)lang;
    InitSettings(st);
    if (st.section < 0 || st.section >= kSectionCount)
        st.section = 0;

    const float s = m.ui_scale;
    const float slop = m.touch_slop * s;
    const ImVec2 p0 = st.panel_pos;
    const ImVec2 p1 = V2(p0.x + (m.nav_w + m.content_w) * s, p0.y + m.panel_h * s);
    const ImVec2 mouse = io.MousePos;
    const bool down = io.MouseDown[0];
    const bool pressed = down && !st.prev_down;
    const bool released = !down && st.prev_down;
    const bool had_capture = st.pointer_captured;
    if (pressed && InRect(mouse, V2(p0.x - slop, p0.y - slop), V2(p1.x + slop, p1.y + slop)))
        st.pointer_captured = true;
    const float dt = io.DeltaTime > 0.0f ? io.DeltaTime : 1.0f / 60.0f;

    const float header_h = m.header_h * s;
    const float nav_w = m.nav_w * s;
    const float nav_top = p0.y + header_h;
    const float nav_bot = p1.y;

    // 面板拖动（头部区域）
    if (pressed && InRect(mouse, p0, V2(p1.x, p0.y + header_h))) {
        st.dragging_panel = true;
        st.drag_anchor = V2(mouse.x - p0.x, mouse.y - p0.y);
    }
    if (st.dragging_panel && down) {
        st.panel_pos =
            V2(std::max(0.0f, mouse.x - st.drag_anchor.x), std::max(0.0f, mouse.y - st.drag_anchor.y));
        if (io.DisplaySize.x > 0)
            st.panel_pos.x =
                std::min(st.panel_pos.x, std::max(0.0f, io.DisplaySize.x - (m.nav_w + m.content_w) * s));
        if (io.DisplaySize.y > 0)
            st.panel_pos.y = std::min(st.panel_pos.y, std::max(0.0f, io.DisplaySize.y - header_h));
    }
    if (released)
        st.dragging_panel = false;

    // 导航点击
    int hover_nav = -1;
    if (!st.dragging_panel && InRect(mouse, V2(p0.x - slop, nav_top), V2(p0.x + nav_w, nav_bot))) {
        const int idx = (int)((mouse.y - nav_top) / (m.nav_item_h * s));
        if (idx >= 0 && idx < kSectionCount)
            hover_nav = idx;
    }
    st.hover_nav = hover_nav;
    if (pressed && hover_nav >= 0 && hover_nav != st.section) {
        st.section = hover_nav;
        st.scroll = st.scroll_target = 0.0f;
        st.active_row = -1;
    }

    // 内容区滚动
    const float visible = std::max(0.0f, m.panel_h - m.header_h - 14.0f);
    const bool over_content =
        !st.dragging_panel && InRect(mouse, V2(p0.x + nav_w, nav_top), V2(p1.x, nav_top + visible * s));
    const float max_scroll = std::max(0.0f, ContentHeight(st.section, m) + m.pad_y - visible);
    if (over_content && st.active_row < 0 && io.MouseWheel != 0.0f)
        st.scroll_target -= io.MouseWheel * m.row_slider_h;
    st.scroll_target = std::clamp(st.scroll_target, 0.0f, max_scroll);
    st.scroll = std::clamp(Ease(st.scroll, st.scroll_target, dt, 18), 0.0f, max_scroll);

    // 行悬停与操作
    const int base = RowBase(st.section);
    st.hover_row = -1;
    if (over_content) {
        const int r = RowAtY(st, st.section, m, p0, mouse.y);
        if (r >= 0 && InRect(mouse, V2(p0.x + nav_w, p0.y + header_h), p1))
            st.hover_row = r;
    }

    if (pressed && st.hover_row >= 0) {
        const Row &row = kSections[st.section].rows[st.hover_row];
        RowState &rs = st.rows[base + st.hover_row];
        st.pressed_row = base + st.hover_row;
        switch (row.kind) {
        case RowKind::Toggle:
            rs.flag = !rs.flag;
            break;
        case RowKind::Dropdown:
            if (row.option_count > 0)
                rs.index = (rs.index + 1) % row.option_count;
            break;
        case RowKind::Action:
            if (st.on_action)
                st.on_action(st.section, st.hover_row, st.user);
            else
                ResetSection(st, st.section);
            break;
        case RowKind::PaletteReset: {
            ImVec2 a, b;
            RowRect(st, st.section, st.hover_row, m, p0, &a, &b);
            const float bx = b.x - m.pad_x * s;
            if (mouse.x > bx - 26.0f * s) { // 命中 RESET
                if (st.on_action)
                    st.on_action(st.section, st.hover_row, st.user);
                else
                    ResetSection(st, st.section);
            } else {
                st.active_row = st.hover_row;
                const float x0 = a.x + m.pad_x * s;
                const float t =
                    std::min(1.0f, std::max(0.0f, (mouse.x - x0) / std::max(1.0f, bx - 26.0f * s - x0)));
                rs.value = row.vmin + (row.vmax - row.vmin) * t;
            }
            break;
        }
        case RowKind::Slider:
        case RowKind::Palette: {
            st.active_row = st.hover_row;
            ImVec2 a, b;
            RowRect(st, st.section, st.hover_row, m, p0, &a, &b);
            const float x0 = a.x + m.pad_x * s;
            const float x1 = b.x - (m.pad_x + (row.kind == RowKind::Slider         ? 16.0f
                                               : row.kind == RowKind::PaletteReset ? 26.0f
                                                                                   : 0.0f)) *
                                       s;
            const float t = std::min(1.0f, std::max(0.0f, (mouse.x - x0) / std::max(1.0f, x1 - x0)));
            rs.value = row.vmin + (row.vmax - row.vmin) * t;
            break;
        }
        default:
            break;
        }
    }

    // 滑块拖动
    if (st.active_row >= kSections[st.section].count)
        st.active_row = -1;
    if (st.active_row >= 0) {
        const Row &row = kSections[st.section].rows[st.active_row];
        if (down && (row.kind == RowKind::Slider || row.kind == RowKind::Palette ||
                     row.kind == RowKind::PaletteReset)) {
            ImVec2 a, b;
            RowRect(st, st.section, st.active_row, m, p0, &a, &b);
            const float x0 = a.x + m.pad_x * s;
            const float x1 = b.x - (m.pad_x + (row.kind == RowKind::Slider         ? 16.0f
                                               : row.kind == RowKind::PaletteReset ? 26.0f
                                                                                   : 0.0f)) *
                                       s;
            const float t = std::min(1.0f, std::max(0.0f, (mouse.x - x0) / std::max(1.0f, x1 - x0)));
            st.rows[base + st.active_row].value = row.vmin + (row.vmax - row.vmin) * t;
        }
        if (released)
            st.active_row = -1;
    }

    if (st.drawn_section != st.section) {
        st.drawn_section = st.section;
        st.section_alpha = 0;
    }
    st.section_alpha = Ease(st.section_alpha, 1, dt, 20);
    st.nav_position = Ease(st.nav_position, (float)st.section, dt, 20);
    st.header_hover =
        Ease(st.header_hover,
             (st.dragging_panel || InRect(mouse, p0, V2(p1.x, p0.y + header_h))) ? 1.0f : 0.0f, dt);
    for (int i = 0; i < kSectionCount; ++i) {
        st.nav_hovers[i] = Ease(st.nav_hovers[i], st.hover_nav == i ? 1.0f : 0.0f, dt);
        st.nav_active[i] = Ease(st.nav_active[i], st.section == i ? 1.0f : 0.0f, dt);
    }
    for (int i = 0; i < (int)st.rows.size(); ++i) {
        auto &rs = st.rows[i];
        const bool hover = i == base + st.hover_row && st.hover_row >= 0;
        const bool held = down && st.pressed_row == i;
        rs.hover = Ease(rs.hover, (hover || held) ? 1.0f : 0.0f, dt);
        rs.press = Ease(rs.press, held ? 1.0f : 0.0f, dt, 28);
        rs.knob = Ease(rs.knob, rs.flag ? 1.0f : 0.0f, dt, 20);
        rs.shown_value = Ease(rs.shown_value, rs.value, dt, 32);
        if (rs.shown_index != rs.index) {
            rs.shown_index = rs.index;
            rs.change = 0;
        }
        rs.change = Ease(rs.change, 1, dt, 22);
    }
    if (!down)
        st.pressed_row = -1;

    st.prev_down = down;
    const bool consumed = InRect(mouse, V2(p0.x - slop, p0.y - slop), V2(p1.x + slop, p1.y + slop)) ||
                          st.dragging_panel || st.active_row >= 0 || had_capture || st.pointer_captured;
    if (!down)
        st.pointer_captured = false;
    return consumed;
}

// ── 绘制 ────────────────────────────────────────────────────────────────
bool DrawSettings(ImDrawList *dl, const SettingsState &st, const Metrics &m, const Colors &c, const Fonts &f,
                  Lang lang) {
    if (!dl || !st.initialized || st.section < 0 || st.section >= kSectionCount)
        return false;
    const float s = m.ui_scale;
    const ImVec2 p0 = st.panel_pos;
    const ImVec2 p1 = V2(p0.x + (m.nav_w + m.content_w) * s, p0.y + m.panel_h * s);
    const float header_h = m.header_h * s;
    const float nav_w = m.nav_w * s;
    const float radius = m.radius * s;
    const float px = m.pad_x * s;

    const TextFont fl{f.label, f.label_px};
    const TextFont fr{f.label, f.row_px};
    const TextFont fs{f.small ? f.small : f.label, f.small_px};

    // 阴影：三层递减透明，模拟 CARD_SHADOW black@152
    for (int i = 3; i >= 1; --i) {
        const float d = (float)i * 3.0f * s;
        dl->AddRectFilled(V2(p0.x - d * 0.5f, p0.y + d * 0.4f), V2(p1.x + d * 0.5f, p1.y + d),
                          IM_COL32(0, 0, 0, 18), radius + 2.0f * s);
    }

    dl->AddRectFilled(p0, p1, c.panel, radius);
    dl->AddRect(p0, p1, c.line, radius, 0, m.border * s);

    // 头部
    dl->AddRectFilled(p0, V2(p1.x, p0.y + header_h), c.header, radius, ImDrawFlags_RoundCornersTop);
    dl->AddLine(V2(p0.x, p0.y + header_h), V2(p1.x, p0.y + header_h), c.line, m.border * s);

    // 折叠箭头（两条线）
    {
        const float ax = p0.x + px + 4.0f * s;
        const float ay = p0.y + header_h * 0.5f;
        dl->AddLine(V2(ax - 2.0f * s, ay - 1.6f * s), V2(ax, ay + 1.4f * s), c.text_faint, 1.0f * s);
        dl->AddLine(V2(ax, ay + 1.4f * s), V2(ax + 2.0f * s, ay - 1.6f * s), c.text_faint, 1.0f * s);
    }
    Text(dl, fl, V2(p0.x + px + 11.0f * s, p0.y + (header_h - f.label_px) * 0.5f - 0.5f * s), c.text,
         lang == Lang::ZH ? "设置" : "Settings");

    dl->AddRectFilled(p0, V2(p1.x, p0.y + header_h), FadeColor(c.text, st.header_hover * 0.025f), radius,
                      ImDrawFlags_RoundCornersTop);
    // 导航
    const float nav_top = p0.y + header_h;
    dl->AddLine(V2(p0.x + nav_w, nav_top), V2(p0.x + nav_w, p1.y), c.line, m.border * s);

    for (int i = 0; i < kSectionCount; ++i) {
        const float y0 = nav_top + i * m.nav_item_h * s;
        const float y1 = y0 + m.nav_item_h * s;
        ImVec2 a(p0.x, y0), b(p0.x + nav_w, y1);
        dl->AddRectFilled(
            a, b, LerpCol(c.panel, c.nav_active, std::max(st.nav_active[i], st.nav_hovers[i] * 0.7f)));

        Text(dl, fr, V2(a.x + px, y0 + (m.nav_item_h * s - f.row_px) * 0.5f - 0.5f * s),
             LerpCol(c.text_dim, c.text, std::max(st.nav_active[i], st.nav_hovers[i])),
             Name(kSections[i].name, kSections[i].zh, lang));
        // 右侧 ›
        const float cx = b.x - px - 3.0f * s;
        const float cy = (y0 + y1) * 0.5f;
        dl->AddLine(V2(cx - 1.4f * s, cy - 2.2f * s), V2(cx + 0.6f * s, cy), c.text_faint, 1.0f * s);
        dl->AddLine(V2(cx + 0.6f * s, cy), V2(cx - 1.4f * s, cy + 2.2f * s), c.text_faint, 1.0f * s);
    }

    const float indicator_y = nav_top + st.nav_position * m.nav_item_h * s;
    dl->AddRectFilled(V2(p0.x, indicator_y + 2 * s),
                      V2(p0.x + 1.5f * s, indicator_y + (m.nav_item_h - 2) * s), c.accent, s);
    // 内容区
    dl->PushClipRect(V2(p0.x + nav_w + 0.5f, nav_top), V2(p1.x, p1.y - 14.0f * s), true);
    const int base = RowBase(st.section);
    for (int i = 0; i < kSections[st.section].count; ++i) {
        DrawTransition row_transition(dl, 0.6f + 0.4f * st.section_alpha);
        const Row &row = kSections[st.section].rows[i];
        const RowState &rs = st.rows[base + i];
        ImVec2 a, b;
        RowRect(st, st.section, i, m, p0, &a, &b);
        const float x0 = a.x + px;
        const float x1 = b.x - px;
        const float cy = (a.y + b.y) * 0.5f;

        if (row.kind != RowKind::Divider)
            dl->AddRectFilled(V2(a.x + s, a.y + s), V2(b.x - s, b.y - s),
                              FadeColor(c.text, 0.025f * rs.hover + 0.025f * rs.press), 2 * s);
        switch (row.kind) {
        case RowKind::Divider:
            dl->AddLine(V2(x0, cy), V2(x1, cy), c.line_soft, m.border * s);
            break;

        case RowKind::Toggle: {
            const float tw = m.toggle_w * s;
            const float th = m.toggle_h * s;
            const float tx = b.x - m.toggle_right * s;
            const ImU32 track =
                LerpCol(LerpCol(c.track_off, c.track_hover, rs.hover * 0.45f), c.accent, rs.knob);
            AddRectFilledR(dl, V2(tx, cy - th * 0.5f), V2(tx + tw, cy + th * 0.5f), track, th * 0.5f);
            const float kx = tx + m.toggle_knob_r * s + 1.0f * s +
                             rs.knob * (tw - 2.0f * (m.toggle_knob_r * s + 1.0f * s));
            dl->AddCircleFilled(V2(kx, cy), m.toggle_knob_r * s,
                                LerpCol(IM_COL32(160, 160, 160, 255), c.knob, rs.knob), 12);
            dl->PushClipRect(a, V2(tx - 3.0f * s, b.y), true);
            Text(dl, fr, V2(x0, cy - f.row_px * 0.5f - 0.5f * s), c.text_dim, Name(row.label, row.zh, lang));
            dl->PopClipRect();
            break;
        }

        case RowKind::Slider: {
            char buf[16];
            snprintf(buf, sizeof(buf), "%d", (int)std::lround(rs.shown_value));
            const float tw_ = 16.0f * s;
            const float track_y = b.y - 8.0f * s;
            const float kx = x0 + (x1 - x0 - tw_) * ((rs.shown_value - row.vmin) / (row.vmax - row.vmin));
            dl->AddRectFilled(V2(x0, track_y), V2(x1 - tw_, track_y + m.slider_track_h * s), c.track_off,
                              1.0f * s);
            dl->AddRectFilled(V2(x0, track_y), V2(kx, track_y + m.slider_track_h * s), c.accent, 1.0f * s);
            dl->AddCircleFilled(V2(kx, track_y + m.slider_track_h * s * 0.5f),
                                (m.slider_knob_r + 0.25f * rs.press) * s, c.knob, 10);
            Text(dl, fr, V2(x0, a.y + m.pad_y * s), c.text_dim, Name(row.label, row.zh, lang));
            const ImVec2 vs = Measure(fs, buf);
            Text(dl, fs, V2(x1 - vs.x, a.y + m.pad_y * s), c.text_faint, buf);
            break;
        }

        case RowKind::Dropdown: {
            const char *val = (row.options && row.option_count > 0)
                                  ? row.options[std::clamp(rs.index, 0, row.option_count - 1)]
                                  : "";
            Text(dl, fr, V2(x0, cy - f.row_px * 0.5f - 0.5f * s), c.text_dim, Name(row.label, row.zh, lang));
            const ImVec2 vs = Measure(fr, val);
            const float vx = x1 - vs.x - 6.0f * s;
            Text(dl, fr, V2(vx, cy - f.row_px * 0.5f - 0.5f * s + (1 - rs.change) * s),
                 FadeColor(c.text, 0.5f + 0.5f * rs.change), val);
            // ▼
            const float chev_x = x1 - 3.0f * s;
            dl->AddLine(V2(chev_x - 2.2f * s, cy - 1.0f * s), V2(chev_x, cy + 1.4f * s), c.text_faint,
                        1.0f * s);
            dl->AddLine(V2(chev_x, cy + 1.4f * s), V2(chev_x + 2.2f * s, cy - 1.0f * s), c.text_faint,
                        1.0f * s);
            break;
        }

        case RowKind::Action: {
            Text(dl, fr, V2(x0, cy - f.row_px * 0.5f - 0.5f * s), c.text_dim, Name(row.label, row.zh, lang));
            const char *act = Name(row.action ? row.action : "RESET",
                                   (row.action && strcmp(row.action, "RESET") == 0) ? "重置" : nullptr, lang);
            const ImVec2 bs = Measure(fs, act);
            const float bx1 = x1;
            const float bx0 = bx1 - bs.x - 8.0f * s;
            dl->AddRectFilled(V2(bx0, cy - 5 * s), V2(bx1, cy + 5 * s),
                              FadeColor(c.accent, rs.hover * 0.08f + rs.press * 0.08f), 2 * s);
            dl->AddRect(V2(bx0, cy - 5 * s), V2(bx1, cy + 5 * s),
                        LerpCol(c.line, FadeColor(c.accent, 0.45f), rs.hover), 2 * s, 0, m.border * s);
            Text(dl, fs, V2(bx0 + 4.0f * s, cy - fs.size * 0.5f - 0.5f * s), c.text_faint, act);
            break;
        }

        case RowKind::PaletteReset: {
            const float by = b.y - 11.0f * s;
            const float bar_x1 = x1 - 26.0f * s;
            DrawPaletteGradient(dl, V2(x0, by), V2(bar_x1, by + 3.0f * s), c.palette, 7, 1.5f * s);
            const float t = (rs.shown_value - row.vmin) / std::max(0.001f, row.vmax - row.vmin);
            dl->AddCircleFilled(V2(x0 + (bar_x1 - x0) * t, by + 1.5f * s), (3.0f + 0.2f * rs.press) * s,
                                c.knob, 12);
            dl->AddRect(V2(x1 - 22.0f * s, by - 4.0f * s), V2(x1, by + 7.0f * s),
                        LerpCol(c.line, FadeColor(c.accent, 0.45f), rs.hover), 2.0f * s, 0, m.border * s);
            Text(dl, fs, V2(x1 - 19.0f * s, by - 2.0f * s), c.text_faint,
                 lang == Lang::ZH ? "重置" : "RESET");
            break;
        }

        case RowKind::Palette: {
            Text(dl, fr, V2(x0, a.y + 1.0f * s), c.text_dim, Name(row.label, row.zh, lang));
            const float by = b.y - 9.0f * s;
            DrawPaletteGradient(dl, V2(x0, by), V2(x1, by + 3.0f * s), c.palette, 7, 1.5f * s);
            const float kx =
                x0 + (x1 - x0) * ((rs.shown_value - row.vmin) / std::max(0.001f, row.vmax - row.vmin));
            dl->AddCircleFilled(V2(kx, by + 1.5f * s), (3.0f + 0.2f * rs.press) * s, c.knob, 12);
            break;
        }

        default:
            break;
        }
    }
    dl->PopClipRect();

    // 右下角版本号
    {
        const char *ver = "Vape 4.21";
        const ImVec2 vs = Measure(fs, ver);
        Text(dl, fs, V2(p1.x - vs.x - 4.0f * s, p1.y - vs.y - 4.0f * s), c.text_faint, ver);
    }

    // 溢出滚动条
    const float visible_h = std::max(0.0f, m.panel_h - m.header_h - 14.0f) * s;
    const float total_h = (ContentHeight(st.section, m) + m.pad_y) * s;
    if (total_h > visible_h + 0.5f) {
        const float bar_h = std::max(8.0f * s, visible_h * visible_h / total_h);
        const float t = st.scroll * s / std::max(1.0f, total_h - visible_h);
        const float y = nav_top + t * (visible_h - bar_h);
        dl->AddRectFilled(V2(p1.x - 2.5f * s, y), V2(p1.x - 1.0f * s, y + bar_h), IM_COL32(58, 57, 58, 255),
                          1.0f * s);
    }

    return true;
}

} // namespace vapeui
