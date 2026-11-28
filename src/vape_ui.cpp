// vape_ui.cpp — ClickGUI 绘制与输入状态机
//
// 组成：
//   DrawMenu            左侧常驻菜单（logo、分类入口、MISC 分组）
//   DrawCategoryPanel   分类面板（头部 + 模块行 + 展开的设置项）
//   BuildLayout         行与展开值行的布局计算
//   DrawTextGui         左下角模块列表
//   order[]             面板层序，点击置顶即移到末尾
//
// 所有坐标以像素为单位，尺寸来自 Metrics（逻辑单位 × ui_scale）。
#include "vapeui/vape_ui.h"
#include "vapeui/vape_animation.h"
#include "vapeui/vape_icons.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace vapeui {
namespace {

constexpr int kMaxRows = 9; // 面板最多显示 9 行（含展开后的值行占位按像素折算）
constexpr int kMaxLayout = 256;

inline ImVec2 V2(float x, float y) { return ImVec2(x, y); }

inline ImU32 LerpCol(ImU32 a, ImU32 b, float t) {
    const ImVec4 ca = ImGui::ColorConvertU32ToFloat4(a);
    const ImVec4 cb = ImGui::ColorConvertU32ToFloat4(b);
    return ImGui::ColorConvertFloat4ToU32(ImVec4(ca.x + (cb.x - ca.x) * t, ca.y + (cb.y - ca.y) * t,
                                                 ca.z + (cb.z - ca.z) * t, ca.w + (cb.w - ca.w) * t));
}

inline bool InRect(ImVec2 p, ImVec2 a, ImVec2 b) {
    return p.x >= a.x && p.x < b.x && p.y >= a.y && p.y < b.y;
}

struct TextFont {
    ImFont *font;
    float size;
};
inline ImVec2 Measure(const TextFont &tf, const char *text) {
    if (!text || !*text)
        return ImVec2(0, 0);
    ImFont *f = tf.font ? tf.font : ImGui::GetFont();
    return f->CalcTextSizeA(tf.size, FLT_MAX, 0.0f, text);
}
inline void Text(ImDrawList *dl, const TextFont &tf, ImVec2 pos, ImU32 col, const char *text) {
    if (!text || !*text)
        return;
    ImFont *f = tf.font ? tf.font : ImGui::GetFont();
    dl->AddText(f, tf.size, pos, col, text);
}

// 值行高度（逻辑单位）：滑条控件 25 / DropdownSelect 15 / BooleanToggle 15
inline float ValHeight(ValueDef::Kind k, const Metrics &m) {
    switch (k) {
    case ValueDef::Num:
        return m.row_slider_h;
    case ValueDef::Mode:
        return m.row_plain_h;
    default:
        return m.row_toggle_h;
    }
}

int ModuleBase(int cat) {
    int base = 0;
    for (int i = 0; i < cat; ++i)
        base += kCategories[i].count;
    return base;
}

inline bool StrEq(const char *a, const char *b) {
    if (!a || !b)
        return false;
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == 0 && *b == 0;
}

inline bool TgHidden(const UiState &st, const char *name) {
    for (const char *h : st.textgui_hidden)
        if (StrEq(h, name))
            return true;
    return false;
}

struct TgEntry {
    int cat, row;
    const char *en;
    const char *zh;
    const char *pinyin;
    float alpha;
    ImU32 color;
    const char *suffix;
    float width = 0.0f;
};

// 单条渲染宽度：主字体(名称) + 后缀字体(后缀 + 空格)，与 TextGuiModuleComparator 一致
float TgEntryWidth(const TgEntry &e, const Metrics &m, const UiState &st, const Fonts &f) {
    ImFont *fnt = f.label ? f.label : ImGui::GetFont();
    ImFont *fsm = f.small ? f.small : fnt;
    if (!fnt || !fsm)
        return 0.0f;
    const float px = m.font_px_row * m.ui_scale * st.textgui_scale;
    const float small = m.font_px_small * m.ui_scale * st.textgui_scale;
    const char *nm = Name(e.en, e.zh, st.lang);
    float w = fnt->CalcTextSizeA(px, FLT_MAX, 0.0f, nm).x;
    if (e.suffix && *e.suffix) {
        w += fsm->CalcTextSizeA(small, FLT_MAX, 0.0f, e.suffix).x;
        w += fsm->CalcTextSizeA(small, FLT_MAX, 0.0f, " ").x;
    }
    return w;
}

// 收集可见条目：已启用或正在淡出，且不在黑名单；按 sortMode 排序
void BuildTgEntries(const UiState &st, const Metrics &m, const Fonts &f, std::vector<TgEntry> &out) {
    out.clear();
    for (int cat = 0; cat < kCategoryCount; ++cat) {
        const int base = ModuleBase(cat);
        for (int i = 0; i < kCategories[cat].count; ++i) {
            const ModuleState &ms = st.modules[base + i];
            const char *en = kCategories[cat].mods[i].name;
            if (TgHidden(st, en))
                continue;
            if (!ms.on && ms.tgui_alpha <= 0.001f)
                continue;
            TgEntry e;
            e.cat = cat;
            e.row = i;
            e.en = en;
            e.zh = kCategories[cat].mods[i].zh;
            e.pinyin = kCategories[cat].mods[i].pinyin;
            e.alpha = ms.tgui_alpha;
            e.color = ms.gui_color ? ms.gui_color : 0;
            e.suffix = ms.suffix;
            out.push_back(e);
        }
    }
    if (st.textgui_sort == 1) { // Alphabetical：中文按拼音，英文按名称
        const bool zh = (st.lang == Lang::ZH);
        std::sort(out.begin(), out.end(), [zh](const TgEntry &a, const TgEntry &b) {
            const char *ka = (zh && a.pinyin) ? a.pinyin : a.en;
            const char *kb = (zh && b.pinyin) ? b.pinyin : b.en;
            return std::strcmp(ka, kb) < 0;
        });
    } else if (st.textgui_sort == 2) { // Length：按渲染宽度降序（源码 Double.compare(w2, w1)）
        for (auto &e : out)
            e.width = TgEntryWidth(e, m, st, f);
        std::sort(out.begin(), out.end(),
                  [](const TgEntry &a, const TgEntry &b) { return a.width > b.width; });
    }
}

float TgRowHeight(const Metrics &m, const UiState &st) {
    return m.font_px_row * m.ui_scale * st.textgui_scale * 1.9f;
}

// 与绘制使用相同的名称宽度、后缀间距和字体，长后缀也可点击。
float TgRight(const TgEntry &e, const UiState &st, const Metrics &m, const Fonts &f) {
    const float s = m.ui_scale * st.textgui_scale;
    ImFont *label = f.label ? f.label : ImGui::GetFont();
    ImFont *small = f.small ? f.small : label;
    float right = 6.0f * m.ui_scale + (2.5f + 4.0f) * s;
    right += label->CalcTextSizeA(m.font_px_row * s, FLT_MAX, 0.0f, Name(e.en, e.zh, st.lang)).x;
    if (e.suffix && *e.suffix)
        right += 4.0f * s + small->CalcTextSizeA(m.font_px_small * s, FLT_MAX, 0.0f, e.suffix).x;
    return right + 4.0f * s;
}

// 命中测试：返回条目索引，-1 未命中。
int TgHitTest(const UiState &st, const Metrics &m, const Fonts &f, ImVec2 p, float *out_y) {
    const float row_h = TgRowHeight(m, st);
    float y = 10.0f * m.ui_scale;
    std::vector<TgEntry> entries;
    BuildTgEntries(st, m, f, entries);
    for (size_t i = 0; i < entries.size(); ++i) {
        const float drawn_y =
            y + 2.0f * m.ui_scale * st.textgui_scale * (1 - std::clamp(entries[i].alpha, 0.0f, 1.0f));
        if (p.y >= drawn_y && p.y < drawn_y + row_h && p.x >= 4.0f * m.ui_scale &&
            p.x < TgRight(entries[i], st, m, f)) {
            if (out_y)
                *out_y = y;
            return (int)i;
        }
        y += row_h;
    }
    return -1;
}

void AdvanceHud(UiState &st, float dt) {
    for (int c = 0; c < kCategoryCount; ++c) {
        const int base = ModuleBase(c);
        for (int i = 0; i < kCategories[c].count; ++i) {
            auto &ms = st.modules[base + i];
            const float target = ms.on && !TgHidden(st, kCategories[c].mods[i].name) ? 1.0f : 0.0f;
            const float step = 0.08f * dt * 60.0f;
            ms.tgui_alpha = ms.tgui_alpha < target ? std::min(target, ms.tgui_alpha + step)
                                                   : std::max(target, ms.tgui_alpha - step);
        }
    }
}

const ModuleValues *ValuesOf(int cat, int row) { return FindModuleValues(kCategories[cat].mods[row].name); }

// ── 布局 ────────────────────────────────────────────────────────────────
struct LayoutRow {
    int row;
    float y0, y1;
};
struct LayoutVal {
    int row, vi;
    float y0, y1, clip_end;
};

struct PanelLayout {
    float content_h = 0.0f;
    LayoutRow rows[kMaxLayout];
    int nrows = 0;
    LayoutVal vals[kMaxLayout * 3];
    int nvals = 0;
};

PanelLayout BuildLayout(const UiState &st, int cat, const Metrics &m) {
    PanelLayout L;
    const int base = ModuleBase(cat);
    const float s = m.ui_scale;
    float y = 0.0f;
    for (int i = 0; i < kCategories[cat].count; ++i) {
        const float rh = m.mod_row_h * s;
        if (L.nrows < kMaxLayout)
            L.rows[L.nrows++] = {i, y, y + rh};
        y += rh;
        const ModuleState &ms = st.modules[base + i];
        if (ms.expand <= 0.0001f)
            continue;
        const ModuleValues *mv = ValuesOf(cat, i);
        if (!mv)
            continue;
        float full = 0;
        for (int v = 0; v < ms.val_count && v < mv->count; ++v)
            full += ValHeight(mv->vals[v].kind, m) * s;
        const float end = y + full * ms.expand;
        float vy = y;
        for (int v = 0; v < ms.val_count && v < mv->count; ++v) {
            const float vh = ValHeight(mv->vals[v].kind, m) * s;
            if (L.nvals < kMaxLayout * 3 && vy < end)
                L.vals[L.nvals++] = {i, v, vy, vy + vh, end};
            vy += vh;
        }
        y = end;
    }
    L.content_h = y;
    return L;
}

ImVec2 MenuSize(const Metrics &m) {
    const float s = m.ui_scale;
    const float h = m.panel_header_h + 3.0f + (float)kCategoryCount * m.nav_item_h + 3.0f + 9.0f + 3.0f +
                    3.0f * m.nav_item_h + 3.0f + 18.0f;
    return V2(m.nav_panel_w * s, h * s);
}

// ── 图标 ────────────────────────────────────────────────────────────────
void DrawCatIcon(ImDrawList *dl, const Icons &ic, int cat, ImVec2 center, float px, ImU32 col, float th) {
    if (ic.cat[cat]) {
        const float half = px * 0.5f;
        dl->AddImage(ic.cat[cat], V2(center.x - half, center.y - half), V2(center.x + half, center.y + half),
                     V2(0, 0), V2(1, 1), col);
        return;
    }
    const float r = px * 0.42f;
    switch (CategoryIconOf(cat)) {
    case CatIcon::Combat:
        dl->AddLine(V2(center.x - r, center.y + r), V2(center.x + r, center.y - r), col, th);
        dl->AddLine(V2(center.x - r, center.y - r), V2(center.x + r, center.y + r), col, th);
        break;
    case CatIcon::Render:
        dl->AddCircle(center, r, col, 12, th);
        dl->AddCircleFilled(center, r * 0.38f, col, 8);
        break;
    case CatIcon::Utility:
        dl->AddLine(V2(center.x - r, center.y + r), V2(center.x + r * 0.6f, center.y - r * 0.6f), col, th);
        dl->AddCircleFilled(V2(center.x + r * 0.6f, center.y - r * 0.6f), r * 0.42f, col, 8);
        break;
    case CatIcon::World:
        dl->AddCircle(center, r, col, 12, th);
        dl->AddLine(V2(center.x - r, center.y), V2(center.x + r, center.y), col, th);
        break;
    case CatIcon::Inventory:
        dl->AddRect(V2(center.x - r, center.y - r * 0.8f), V2(center.x + r, center.y + r * 0.8f), col, 1.0f,
                    0, th);
        dl->AddLine(V2(center.x - r, center.y), V2(center.x + r, center.y), col, th);
        break;
    }
}

void DrawGrip(ImDrawList *dl, ImVec2 right_center, float s, ImU32 col) {
    for (int row = 0; row < 3; ++row)
        for (int k = 0; k < 2; ++k)
            dl->AddCircleFilled(V2(right_center.x - 1.5f * s + (float)k * 2.4f * s,
                                   right_center.y - 2.2f * s + (float)row * 2.2f * s),
                                0.55f * s, col, 6);
}

void DrawDots(ImDrawList *dl, ImVec2 center, float s, ImU32 col) {
    for (int i = -1; i <= 1; ++i)
        dl->AddCircleFilled(V2(center.x, center.y + (float)i * 2.4f * s), 0.6f * s, col, 6);
}

// 开关轨道 12.5×7（开关控件）
void DrawSwitch(ImDrawList *dl, ImVec2 right_center, float s, float on, float hover, float press,
                const Colors &c) {
    const float tw = 12.5f * s, th = 7.0f * s;
    const ImVec2 a(right_center.x - tw, right_center.y - th * 0.5f);
    const ImU32 track =
        LerpCol(LerpCol(IM_COL32(82, 85, 92, 255), c.track_hover, hover * 0.45f), c.module_on, on);
    dl->AddRectFilled(a, V2(a.x + tw, a.y + th), track, th * 0.5f);
    dl->AddRect(a, V2(a.x + tw, a.y + th), LerpCol(c.state_outline, c.state_mark, on), th * 0.5f, 0,
                0.6f * s);
    const float kr = (2.0f + 0.18f * press) * s;
    const float kx = a.x + kr + 1.0f * s + (on * (tw - 2.0f * (kr + 1.0f * s)));
    dl->AddCircleFilled(V2(kx, right_center.y), kr,
                        LerpCol(IM_COL32(226, 229, 233, 255), c.module_on_text, on), 10);
}

} // namespace

// ── 初始化 ──────────────────────────────────────────────────────────────
void InitState(UiState &st, const Metrics &m) {
    if (st.initialized)
        return;
    st.modules.clear();
    st.values.clear();
    for (int c = 0; c < kCategoryCount; ++c) {
        for (int i = 0; i < kCategories[c].count; ++i) {
            ModuleState ms;
            ms.on = kCategories[c].mods[i].on_by_default;
            ms.anim = ms.on ? 1.0f : 0.0f;
            ms.tgui_alpha = ms.on ? 1.0f : 0.0f;
            ms.val_base = (int)st.values.size();
            const ModuleValues *mv = ValuesOf(c, i);
            ms.val_count = mv ? mv->count : 0;
            if (mv) {
                for (int v = 0; v < mv->count; ++v) {
                    ValueState vs;
                    const ValueDef &vd = mv->vals[v];
                    vs.b = (vd.kind == ValueDef::Bool) ? (vd.def != 0.0f) : false;
                    vs.f = vd.def;
                    vs.i = 0;
                    vs.toggle = vs.b ? 1.0f : 0.0f;
                    vs.shown_value = vs.f;
                    st.values.push_back(vs);
                }
            }
            st.modules.push_back(ms);
        }
    }
    for (int i = 0; i < kCategoryCount; ++i)
        st.order[i] = i;

    // 默认位置（逻辑单位 32 / 152 起）按 ui_scale 换算为屏幕像素
    const float s = m.ui_scale;
    st.nav_pos = ImVec2(32.0f * s, 32.0f * s);
    const float gap = 8.0f, first_x = 152.0f;
    for (int c = 0; c < kCategoryCount; ++c) {
        st.panels[c].open = (c < 3);
        st.panels[c].pos = ImVec2((first_x + (float)c * (m.mod_panel_w + gap)) * s, 32.0f * s);
        st.panels[c].collapse = 1.0f;
        st.panels[c].appearance = st.nav_active[c] = st.panels[c].open ? 1.0f : 0.0f;
    }
    InitSettings(st.settings);
    // 首帧直接采用宿主指定的状态，初始隐藏的页面不会闪出菜单。
    st.menu_visibility = st.visible ? 1.0f : 0.0f;
    st.initialized = true;
}

void CollectGlyphs(ImFontGlyphRangesBuilder &b) {
    b.AddRanges(ImGui::GetIO().Fonts->GetGlyphRangesDefault());
    for (int c = 0; c < kCategoryCount; ++c) {
        b.AddText(kCategories[c].name);
        if (kCategories[c].zh)
            b.AddText(kCategories[c].zh);
        for (int i = 0; i < kCategories[c].count; ++i) {
            b.AddText(kCategories[c].mods[i].name);
            if (kCategories[c].mods[i].zh)
                b.AddText(kCategories[c].mods[i].zh);
        }
    }
    for (const auto &mv : kModuleValues) {
        for (int i = 0; i < mv.count; ++i) {
            const ValueDef &v = mv.vals[i];
            b.AddText(v.name);
            if (v.zh)
                b.AddText(v.zh);
            if (v.unit)
                b.AddText(v.unit);
            for (int k = 0; k < v.nopts; ++k)
                b.AddText(v.opts[k]);
        }
    }
    for (int s = 0; s < kSectionCount; ++s) {
        b.AddText(kSections[s].name);
        if (kSections[s].zh)
            b.AddText(kSections[s].zh);
        for (int r = 0; r < kSections[s].count; ++r) {
            b.AddText(kSections[s].rows[r].label);
            if (kSections[s].rows[r].zh)
                b.AddText(kSections[s].rows[r].zh);
            const auto &row = kSections[s].rows[r];
            for (int i = 0; row.options && i < row.option_count; ++i)
                b.AddText(row.options[i]);
        }
    }
    static const char *kExtra[] = {"设置", "其他", "好友", "配置", "宏",  "中",
                                   "重置", "开",   "关",   "VAPE", "4.21"};
    for (const char *e : kExtra)
        b.AddText(e);
    b.AddText("已展开已收起已开已关");
}

// ── 输入 ────────────────────────────────────────────────────────────────
void SetVisible(UiState &st, bool visible) {
    if (st.visible == visible)
        return;
    st.visible = visible;
    st.nav_dragging = st.drag_value = false;
    st.input_owner = -1;
    st.popup_cat = st.popup_draw_cat = -1;
    st.popup_alpha = 0;
    st.drag_value_cat = st.drag_value_row = st.drag_value_index = -1;
    for (auto &panel : st.panels)
        panel.dragging = false;
    st.settings.dragging_panel = st.settings.pointer_captured = false;
    st.settings.active_row = -1;
    // 显示切换发生在按住鼠标期间时，等待松开再接受下一次按下。
    st.prev_down = st.prev_right = st.settings.prev_down = true;
}

bool Update(ImGuiIO &io, UiState &st, const Metrics &m, const Fonts &fonts) {
    InitState(st, m);
    const float s = m.ui_scale;
    const float slop = m.touch_slop * s;
    const ImVec2 mouse = io.MousePos;
    const bool down = io.MouseDown[0], rdown = io.MouseDown[1];
    const bool pressed = down && !st.prev_down;
    const bool right_pressed = rdown && !st.prev_right;
    const float dt = io.DeltaTime > 0.0f ? io.DeltaTime : 1.0f / 60.0f;
    const float hh = m.panel_header_h * s, row_h = m.mod_row_h * s;
    const bool had_capture = st.input_owner != -1;
    st.hover_panel = st.hover_row = st.nav_hover = st.hover_value = -1;
    // 先推进显隐，再处理隐藏分支；反向切换沿用当前进度，不重置或跳帧。
    if (std::isfinite(dt)) {
        const float target = st.visible ? 1.0f : 0.0f;
        const float step = dt / 0.20f;
        st.menu_visibility = std::clamp(st.menu_visibility + (st.visible ? step : -step), 0.0f, 1.0f);
        if (std::fabs(st.menu_visibility - target) < 0.0001f)
            st.menu_visibility = target;
    }
    if (!st.visible) {
        AdvanceHud(st, dt);
        bool consumed = st.input_owner == -5;
        if (st.show_textgui && st.textgui_click_disable) {
            const int hit = TgHitTest(st, m, fonts, mouse, nullptr);
            if (hit >= 0) {
                consumed = true;
                if (pressed) {
                    std::vector<TgEntry> entries;
                    BuildTgEntries(st, m, fonts, entries);
                    const auto &e = entries[hit];
                    auto &ms = st.modules[ModuleBase(e.cat) + e.row];
                    if (ms.on) {
                        ms.on = false;
                        if (st.on_module_toggle)
                            st.on_module_toggle(e.cat, e.row, false, st.user);
                    }
                    st.input_owner = -5;
                }
            }
        }
        if (!down)
            st.input_owner = -1;
        st.prev_down = down;
        st.prev_right = rdown;
        st.settings.prev_down = down;
        return consumed;
    }
    auto clamp_panel = [&](ImVec2 p, float width) {
        p.x = std::max(0.0f, p.x);
        p.y = std::max(0.0f, p.y);
        if (io.DisplaySize.x > 0)
            p.x = std::min(p.x, std::max(0.0f, io.DisplaySize.x - width));
        if (io.DisplaySize.y > 0)
            p.y = std::min(p.y, std::max(0.0f, io.DisplaySize.y - hh));
        return p;
    };
    auto bring_to_front = [&st](int c) {
        for (int k = 0; k < kCategoryCount; ++k)
            if (st.order[k] == c) {
                for (int j = k; j < kCategoryCount - 1; ++j)
                    st.order[j] = st.order[j + 1];
                st.order[kCategoryCount - 1] = c;
                break;
            }
    };
    for (auto &ms : st.modules)
        ms.expand = Ease(ms.expand, ms.expanded ? 1.0f : 0.0f, dt, 20);
    for (auto &ps : st.panels) {
        ps.appearance = Ease(ps.appearance, ps.open ? 1.0f : 0.0f, dt, 18);
        ps.collapse = Ease(ps.collapse, ps.collapsed ? 0.0f : 1.0f, dt, 18);
    }
    // 每帧缓存布局；同一帧展开后只重算受影响的分类。
    PanelLayout layouts[kCategoryCount];
    for (int c = 0; c < kCategoryCount; ++c)
        layouts[c] = BuildLayout(st, c, m);
    bool gesture = st.nav_dragging || st.drag_value;
    for (const auto &ps : st.panels)
        gesture = gesture || ps.dragging;
    bool consumed = false, blocked = false;
    // 绘制最上层的设置页先接收输入，已有的下层拖动保持捕获。
    if (st.show_settings && !gesture && st.popup_cat < 0 && (st.input_owner == -1 || st.input_owner == -2)) {
        consumed = UpdateSettings(io, st.settings, m, st.lang);
        if (consumed && pressed)
            st.input_owner = -2;
        blocked = consumed || st.input_owner == -2;
    } else {
        st.settings.prev_down = down;
        st.settings.hover_row = -1;
        if (!st.show_settings) {
            st.settings.dragging_panel = st.settings.pointer_captured = false;
            st.settings.active_row = -1;
        }
    }
    // 弹层整次点击独占输入，关闭/选择都不再派发给后面的面板。
    if (!blocked && st.popup_cat >= 0) {
        const bool valid_cat = st.popup_cat < kCategoryCount;
        const bool valid_row =
            valid_cat && st.popup_row >= 0 && st.popup_row < kCategories[st.popup_cat].count;
        const ModuleValues *mv = valid_row ? ValuesOf(st.popup_cat, st.popup_row) : nullptr;
        if (!mv || st.popup_value < 0 || st.popup_value >= mv->count || !st.panels[st.popup_cat].open ||
            !st.modules[ModuleBase(st.popup_cat) + st.popup_row].expanded) {
            st.popup_cat = -1;
        } else {
            consumed = blocked = true;
            if (pressed) {
                if (InRect(mouse, st.popup_rect_a, st.popup_rect_b)) {
                    const int idx = (int)((mouse.y - st.popup_rect_a.y) / (14.0f * s));
                    if (idx >= 0 && idx < mv->vals[st.popup_value].nopts)
                        st.values[st.modules[ModuleBase(st.popup_cat) + st.popup_row].val_base +
                                  st.popup_value]
                            .i = idx;
                }
                st.popup_cat = -1;
                st.input_owner = -3;
            }
        }
    }
    if (!blocked && st.popup_cat < 0 && st.popup_draw_cat >= 0 && st.popup_alpha > 0.01f &&
        InRect(mouse, st.popup_rect_a, st.popup_rect_b)) {
        consumed = blocked = true;
        if (pressed)
            st.input_owner = -3;
    }
    if (gesture) {
        consumed = blocked = true;
        if (st.nav_dragging) {
            if (down)
                st.nav_pos = clamp_panel(V2(mouse.x - st.nav_drag_anchor.x, mouse.y - st.nav_drag_anchor.y),
                                         m.nav_panel_w * s);
            else
                st.nav_dragging = false;
        }
        for (auto &ps : st.panels)
            if (ps.dragging) {
                if (down && ps.open)
                    ps.pos = clamp_panel(V2(mouse.x - ps.drag_anchor.x, mouse.y - ps.drag_anchor.y),
                                         m.mod_panel_w * s);
                else
                    ps.dragging = false;
            }
    }
    auto update_number = [&]() {
        const int c = st.drag_value_cat, r = st.drag_value_row, v = st.drag_value_index;
        if (c < 0 || c >= kCategoryCount || r < 0 || r >= kCategories[c].count)
            return false;
        const auto *mv = ValuesOf(c, r);
        auto &ms = st.modules[ModuleBase(c) + r];
        if (!mv || v < 0 || v >= mv->count || !st.panels[c].open || st.panels[c].collapsed || !ms.expanded)
            return false;
        const auto &vd = mv->vals[v];
        const float x0 = st.panels[c].pos.x + 9.0f * s, x1 = st.panels[c].pos.x + (m.mod_panel_w - 9.0f) * s;
        const float t = std::clamp((mouse.x - x0) / std::max(1.0f, x1 - x0), 0.0f, 1.0f);
        st.values[ms.val_base + v].f = vd.mn + (vd.mx - vd.mn) * t;
        return true;
    };
    if (st.drag_value && (!down || !update_number()))
        st.drag_value = false;
    if (!blocked && (st.input_owner == -1 || st.input_owner >= 0 || st.input_owner == -4)) {
        int hit_cat = -1;
        for (int oi = kCategoryCount - 1; oi >= 0; --oi) {
            const int c = st.order[oi];
            const auto &ps = st.panels[c];
            if (!ps.open && ps.appearance <= 0.01f)
                continue;
            const float h = hh + std::min(layouts[c].content_h, kMaxRows * row_h) * ps.collapse;
            if (InRect(mouse, V2(ps.pos.x - slop, ps.pos.y - slop),
                       V2(ps.pos.x + m.mod_panel_w * s + slop, ps.pos.y + h + slop))) {
                hit_cat = c;
                break;
            }
        }
        if (hit_cat >= 0) {
            const int c = hit_cat;
            auto &ps = st.panels[c];
            const auto &lay = layouts[c];
            const ImVec2 pa = ps.pos,
                         pb = V2(pa.x + m.mod_panel_w * s,
                                 pa.y + hh + std::min(lay.content_h, kMaxRows * row_h) * ps.collapse);
            consumed = true;
            st.hover_panel = c;
            if (pressed) {
                st.input_owner = c;
                if (ps.open)
                    bring_to_front(c);
            }
            if (ps.open && InRect(mouse, pa, V2(pb.x, pa.y + hh))) {
                if (pressed) {
                    ps.dragging = true;
                    ps.drag_anchor = V2(mouse.x - pa.x, mouse.y - pa.y);
                }
                if (right_pressed)
                    ps.collapsed = !ps.collapsed;
            } else if (ps.open && !ps.collapsed && InRect(mouse, V2(pa.x, pa.y + hh), pb)) {
                const float y = mouse.y - pa.y - hh + ps.scroll;
                const int base = ModuleBase(c);
                bool module_hit = false;
                for (int ri = 0; ri < lay.nrows; ++ri) {
                    const auto &r = lay.rows[ri];
                    if (y < r.y0 || y >= r.y1)
                        continue;
                    module_hit = true;
                    st.hover_row = r.row;
                    if (pressed) {
                        auto &ms = st.modules[base + r.row];
                        st.active_module = base + r.row;
                        if (mouse.x >= pb.x - 16.0f * s) {
                            if (ms.val_count > 0)
                                ms.expanded = !ms.expanded;
                        } else {
                            ms.on = !ms.on;
                            if (st.on_module_toggle)
                                st.on_module_toggle(c, r.row, ms.on, st.user);
                        }
                    }
                    break;
                }
                if (!module_hit)
                    for (int vi = 0; vi < lay.nvals; ++vi) {
                        const auto &v = lay.vals[vi];
                        if (y < v.y0 || y >= std::min(v.y1, v.clip_end) || !st.modules[base + v.row].expanded)
                            continue;
                        st.hover_value = st.modules[base + v.row].val_base + v.vi;
                        if (!pressed)
                            break;
                        st.active_value = st.hover_value;
                        const auto *mv = ValuesOf(c, v.row);
                        if (!mv || v.vi >= mv->count)
                            break;
                        const auto &vd = mv->vals[v.vi];
                        auto &vs = st.values[st.modules[base + v.row].val_base + v.vi];
                        if (vd.kind == ValueDef::Bool)
                            vs.b = !vs.b;
                        else if (vd.kind == ValueDef::Mode && vd.nopts > 0) {
                            st.popup_cat = c;
                            st.popup_row = v.row;
                            st.popup_value = v.vi;
                            st.popup_draw_cat = c;
                            st.popup_draw_row = v.row;
                            st.popup_draw_value = v.vi;
                            st.popup_alpha = 0;
                            st.popup_hovers.assign(vd.nopts, 0.0f);
                            st.popup_selection = (float)vs.i;
                            const float height = 14.0f * s * vd.nopts;
                            float py = pa.y + hh + v.y1 - ps.scroll;
                            if (io.DisplaySize.y > 0 && py + height > io.DisplaySize.y)
                                py = std::max(0.0f, pa.y + hh + v.y0 - ps.scroll - height);
                            st.popup_rect_a = V2(pa.x + 6.0f * s, py);
                            st.popup_rect_b = V2(pb.x - 6.0f * s, py + height);
                        } else if (vd.kind == ValueDef::Num) {
                            st.drag_value = true;
                            st.drag_value_cat = c;
                            st.drag_value_row = v.row;
                            st.drag_value_index = v.vi;
                            update_number();
                        }
                        break;
                    }
            }
            if (ps.open && !ps.collapsed && !ps.dragging && !st.drag_value && io.MouseWheel != 0)
                ps.scroll_target -= io.MouseWheel * row_h;
            layouts[c] = BuildLayout(st, c, m);
        } else {
            const ImVec2 size = MenuSize(m), ma = st.nav_pos, mb = V2(ma.x + size.x, ma.y + size.y);
            if (InRect(mouse, V2(ma.x - slop, ma.y - slop), V2(mb.x + slop, mb.y + slop))) {
                consumed = true;
                if (pressed)
                    st.input_owner = -4;
                const ImVec2 la(mb.x - 22.0f * s, ma.y + 3.0f * s), lb(mb.x - 4.0f * s, ma.y + hh - 3.0f * s);
                if (InRect(mouse, ma, V2(mb.x, ma.y + hh))) {
                    if (pressed &&
                        InRect(mouse, V2(la.x - slop, la.y - slop), V2(lb.x + slop, lb.y + slop))) {
                        st.lang = st.lang == Lang::EN ? Lang::ZH : Lang::EN;
                        st.active_nav = -2;
                    } else if (pressed) {
                        st.nav_dragging = true;
                        st.nav_drag_anchor = V2(mouse.x - ma.x, mouse.y - ma.y);
                    }
                } else {
                    const float y = ma.y + hh + 3.0f * s;
                    const int i = (int)std::floor((mouse.y - y) / (m.nav_item_h * s));
                    if (i >= 0 && i < kCategoryCount) {
                        st.nav_hover = i;
                        if (pressed) {
                            st.active_nav = i;
                            st.panels[i].open = !st.panels[i].open;
                            if (st.panels[i].open) {
                                st.panels[i].pos = clamp_panel(st.panels[i].pos, m.mod_panel_w * s);
                                bring_to_front(i);
                            }
                        }
                    }
                }
            }
        }
    }
    for (int c = 0; c < kCategoryCount; ++c) {
        auto &ps = st.panels[c];
        const float max_scroll = std::max(0.0f, layouts[c].content_h - kMaxRows * row_h);
        ps.scroll_target = std::clamp(ps.scroll_target, 0.0f, max_scroll);
        ps.scroll = std::clamp(Ease(ps.scroll, ps.scroll_target, dt, 18), 0.0f, max_scroll);
    }
    AdvanceHud(st, dt);
    if (!consumed && st.input_owner == -1 && st.show_textgui && st.textgui_click_disable) {
        const int hit = TgHitTest(st, m, fonts, mouse, nullptr);
        if (hit >= 0) {
            consumed = true;
            if (pressed) {
                std::vector<TgEntry> entries;
                BuildTgEntries(st, m, fonts, entries);
                const auto &e = entries[hit];
                auto &ms = st.modules[ModuleBase(e.cat) + e.row];
                if (ms.on) {
                    ms.on = false;
                    if (st.on_module_toggle)
                        st.on_module_toggle(e.cat, e.row, false, st.user);
                }
                st.input_owner = -5;
            }
        }
    }
    for (int c = 0; c < kCategoryCount; ++c) {
        auto &ps = st.panels[c];
        const bool header = st.hover_panel == c && mouse.y < ps.pos.y + hh;
        ps.header_hover = Ease(ps.header_hover, (header || ps.dragging) ? 1.0f : 0.0f, dt);
        ps.header_press = Ease(ps.header_press, ps.dragging ? 1.0f : 0.0f, dt, 26);
        ps.scrollbar =
            Ease(ps.scrollbar,
                 (st.hover_panel == c || std::fabs(ps.scroll_target - ps.scroll) > 0.3f) ? 1.0f : 0.0f, dt);
        st.nav_active[c] = Ease(st.nav_active[c], ps.open ? 1.0f : 0.0f, dt);
        const int base = ModuleBase(c);
        for (int r = 0; r < kCategories[c].count; ++r) {
            auto &ms = st.modules[base + r];
            ms.anim = Ease(ms.anim, ms.on ? 1.0f : 0.0f, dt, 20);
            const bool held = down && st.active_module == base + r;
            ms.hover = Ease(ms.hover, ((st.hover_panel == c && st.hover_row == r) || held) ? 1.0f : 0.0f, dt);
            ms.press = Ease(ms.press, held ? 1.0f : 0.0f, dt, 28);
        }
    }
    for (int i = 0; i < (int)st.values.size(); ++i) {
        auto &vs = st.values[i];
        const bool held = down && st.active_value == i;
        vs.hover = Ease(vs.hover, (st.hover_value == i || held) ? 1.0f : 0.0f, dt);
        vs.press = Ease(vs.press, held ? 1.0f : 0.0f, dt, 28);
        vs.toggle = Ease(vs.toggle, vs.b ? 1.0f : 0.0f, dt, 20);
        vs.shown_value = Ease(vs.shown_value, vs.f, dt, 32);
        if (vs.shown_index != vs.i) {
            vs.shown_index = vs.i;
            vs.change = 0;
        }
        vs.change = Ease(vs.change, 1, dt, 22);
    }
    const auto menu_size = MenuSize(m);
    const bool menu_hover =
        st.hover_panel < 0 && !blocked &&
        InRect(mouse, st.nav_pos, V2(st.nav_pos.x + menu_size.x, st.nav_pos.y + menu_size.y));
    const float ny = st.nav_pos.y + hh + 3.0f * s;
    for (int i = 0; i < 12; ++i) {
        bool hover = false;
        if (i < kCategoryCount)
            hover = menu_hover && st.nav_hover == i;
        else if (i < 8) {
            const float y = ny + kCategoryCount * m.nav_item_h * s + 15.0f * s + (i - 5) * m.nav_item_h * s;
            hover = menu_hover && mouse.y >= y && mouse.y < y + m.nav_item_h * s;
        } else {
            const float y =
                ny + kCategoryCount * m.nav_item_h * s + 15.0f * s + 3 * m.nav_item_h * s + 8.0f * s;
            hover = menu_hover && std::fabs(mouse.x - (st.nav_pos.x + (9.0f + 9.0f * (i - 8)) * s)) < 4 * s &&
                    std::fabs(mouse.y - y) < 5 * s;
        }
        st.nav_hovers[i] = Ease(st.nav_hovers[i], hover ? 1.0f : 0.0f, dt);
        st.nav_presses[i] = Ease(st.nav_presses[i],
                                 (down && (st.active_nav == i || (i >= 5 && hover))) ? 1.0f : 0.0f, dt, 28);
    }
    const bool lang_hover =
        menu_hover && InRect(mouse, V2(st.nav_pos.x + menu_size.x - 22 * s, st.nav_pos.y + 3 * s),
                             V2(st.nav_pos.x + menu_size.x - 4 * s, st.nav_pos.y + hh - 3 * s));
    st.language_hover = Ease(st.language_hover, lang_hover ? 1.0f : 0.0f, dt);
    st.language_press = Ease(st.language_press, (down && st.active_nav == -2) ? 1.0f : 0.0f, dt, 28);
    if (st.shown_lang != st.lang) {
        st.shown_lang = st.lang;
        st.language_change = 0;
    }
    st.language_change = Ease(st.language_change, 1, dt, 22);
    st.popup_alpha = Ease(st.popup_alpha, st.popup_cat >= 0 ? 1.0f : 0.0f, dt, 22);
    st.popup_hover = -1;
    if (st.popup_cat >= 0 && InRect(mouse, st.popup_rect_a, st.popup_rect_b))
        st.popup_hover = (int)((mouse.y - st.popup_rect_a.y) / (14 * s));
    for (int i = 0; i < (int)st.popup_hovers.size(); ++i)
        st.popup_hovers[i] = Ease(st.popup_hovers[i], st.popup_hover == i ? 1.0f : 0.0f, dt);
    if (st.popup_draw_cat >= 0) {
        const auto &ms = st.modules[ModuleBase(st.popup_draw_cat) + st.popup_draw_row];
        st.popup_selection =
            Ease(st.popup_selection, (float)st.values[ms.val_base + st.popup_draw_value].i, dt, 22);
    }
    if (st.popup_alpha <= 0.0001f && st.popup_cat < 0)
        st.popup_draw_cat = -1;
    if (!down)
        st.active_module = st.active_value = st.active_nav = -1;
    consumed = consumed || had_capture || st.input_owner != -1;
    if (!down)
        st.input_owner = -1;
    st.prev_down = down;
    st.prev_right = rdown;
    return consumed;
}

// ── 绘制 ────────────────────────────────────────────────────────────────
namespace {

void DrawMenu(ImDrawList *dl, const UiState &st, const Metrics &m, const Colors &c, const Fonts &f,
              const Icons &ic) {
    const float s = m.ui_scale;
    const ImVec2 a = st.nav_pos;
    const ImVec2 sz = MenuSize(m);
    const ImVec2 b = V2(a.x + sz.x, a.y + sz.y);
    const float hh = m.panel_header_h * s;
    const TextFont fn{f.label, f.row_px};
    const TextFont fs{f.small ? f.small : f.label, f.small_px};

    dl->AddRectFilled(V2(a.x - 1.0f * s, a.y - 1.0f * s), V2(b.x + 1.0f * s, b.y + 1.0f * s), c.line,
                      2.1f * s);
    dl->AddRectFilled(a, b, c.panel, m.radius * s);

    // logo：仓库 vapelogo.png + v4.png（无纹理时回退文字）
    if (ic.logo) {
        const float lh = ic.logo_h * s, lw = lh * 178.0f / 53.0f;
        dl->AddImage(ic.logo, V2(a.x + 6.0f * s, a.y + (hh - lh) * 0.5f),
                     V2(a.x + 6.0f * s + lw, a.y + (hh + lh) * 0.5f));
        if (ic.v4) {
            const float vh = ic.v4_h * s, vw = vh * 76.0f / 53.0f;
            dl->AddImage(ic.v4, V2(a.x + 6.0f * s + lw + 3.0f * s, a.y + (hh - vh) * 0.5f),
                         V2(a.x + 6.0f * s + lw + 3.0f * s + vw, a.y + (hh + vh) * 0.5f), V2(0, 0), V2(1, 1),
                         c.accent);
        }
    } else {
        Text(dl, fn, V2(a.x + 6.0f * s, a.y + (hh - f.row_px) * 0.5f), c.text, "VAPE");
        Text(dl, fs, V2(a.x + 6.0f * s + Measure(fn, "VAPE").x + 4.0f * s, a.y + (hh - f.small_px) * 0.5f),
             c.accent, "4.21");
    }

    // 语言切换按钮
    {
        const ImVec2 la(b.x - 22.0f * s, a.y + 3.0f * s), lb(b.x - 4.0f * s, a.y + hh - 3.0f * s);
        const float inset = st.language_press * 0.5f * s;
        dl->AddRectFilled(V2(la.x + inset, la.y + inset), V2(lb.x - inset, lb.y - inset),
                          FadeColor(c.accent, st.language_hover * 0.09f + st.language_press * 0.06f), 2 * s);
        dl->AddRect(la, lb, LerpCol(c.line, FadeColor(c.accent, 0.45f), st.language_hover), 2 * s, 0, s);
        const char *tag = (st.lang == Lang::ZH) ? "中" : "EN";
        const ImVec2 tw = Measure(fs, tag);
        Text(
            dl, fs,
            V2((la.x + lb.x - tw.x) * 0.5f, (la.y + lb.y - f.small_px) * 0.5f + st.language_press * 0.5f * s),
            FadeColor(LerpCol(c.text_dim, c.text, st.language_hover), 0.5f + 0.5f * st.language_change), tag);
    }

    float y = a.y + hh + 3.0f * s;
    const float item_h = m.nav_item_h * s;
    for (int i = 0; i < kCategoryCount; ++i, y += item_h) {
        const float active = st.nav_active[i];
        dl->AddRectFilled(V2(a.x + s, y), V2(b.x - s, y + item_h), LerpCol(c.panel, c.nav_open, active));
        dl->AddRectFilled(V2(a.x + s, y + 2 * s), V2(a.x + 3 * s, y + item_h - 2 * s),
                          FadeColor(c.state_mark, active), s);
        dl->AddRectFilled(V2(a.x + s, y), V2(b.x - s, y + item_h),
                          FadeColor(c.text, 0.035f * st.nav_hovers[i] + 0.025f * st.nav_presses[i]));
        const ImU32 item_color = LerpCol(c.module_off_text, IM_COL32(245, 255, 251, 255), active);
        const float shift = (st.nav_hovers[i] - st.nav_presses[i] * 0.4f) * s;
        DrawCatIcon(dl, ic, i, V2(a.x + 10 * s, y + item_h * 0.5f), ic.cat_px * s,
                    LerpCol(c.module_off_text, c.state_mark, active), s);
        const float badge_left = b.x - 34 * s, badge_right = b.x - 5 * s;
        dl->PushClipRect(V2(a.x + 20 * s, y), V2(badge_left - 3 * s, y + item_h), true);
        Text(dl, fn, V2(a.x + 20 * s + shift, y + (item_h - f.row_px) * 0.5f), item_color,
             Name(kCategories[i].name, kCategories[i].zh, st.lang));
        dl->PopClipRect();
        dl->AddRectFilled(V2(badge_left, y + 5 * s), V2(badge_right, y + item_h - 5 * s),
                          LerpCol(IM_COL32(42, 43, 47, 255), c.module_on, active), 2 * s);
        const char *status = st.lang == Lang::ZH ? (st.panels[i].open ? "已展开" : "已收起")
                                                 : (st.panels[i].open ? "OPEN" : "CLOSED");
        const ImVec2 status_size = Measure(fs, status);
        Text(dl, fs, V2((badge_left + badge_right - status_size.x) * 0.5f, y + (item_h - f.small_px) * 0.5f),
             LerpCol(c.module_off_text, c.module_on_text, active), status);
    }

    y += 3.0f * s;
    dl->AddLine(V2(a.x + 6.0f * s, y), V2(b.x - 6.0f * s, y), c.line_soft, 1.0f * s);
    y += 3.0f * s;
    Text(dl, fs, V2(a.x + 7.0f * s, y), c.text_faint, st.lang == Lang::ZH ? "其他" : "MISC");
    y += 9.0f * s;
    const char *misc_en[] = {"Friends", "Profiles", "Macros"};
    const char *misc_zh[] = {"好友", "配置", "宏"};
    const char **misc = (st.lang == Lang::ZH) ? misc_zh : misc_en;
    for (int i = 0; i < 3; ++i, y += item_h) {
        dl->AddRectFilled(V2(a.x + s, y), V2(b.x - s, y + item_h),
                          FadeColor(c.text, 0.04f * st.nav_hovers[5 + i]));
        Text(dl, fn, V2(a.x + (10 + st.nav_hovers[5 + i]) * s, y + (item_h - f.row_px) * 0.5f),
             LerpCol(c.text_dim, c.text, st.nav_hovers[5 + i]), misc[i]);
    }

    dl->AddLine(V2(a.x + 6.0f * s, y), V2(b.x - 6.0f * s, y), c.line_soft, 1.0f * s);
    const ImVec2 qa(a.x + 9.0f * s, y + 8.0f * s);
    for (int i = 0; i < 4; ++i)
        dl->AddCircleFilled(V2(qa.x + i * 9 * s, qa.y),
                            (1.6f + 0.18f * st.nav_hovers[8 + i] - 0.12f * st.nav_presses[8 + i]) * s,
                            LerpCol(c.text_faint, c.accent, st.nav_hovers[8 + i] * 0.55f), 10);
}

void DrawCategoryPanel(ImDrawList *dl, const UiState &st, int cat, const Metrics &m, const Colors &c,
                       const Fonts &f, const Icons &ic) {
    const PanelState &ps = st.panels[cat];
    if (!ps.open && ps.appearance <= 0.01f)
        return;
    DrawTransition panel_transition(dl, ps.appearance);
    const float s = m.ui_scale;
    const PanelLayout lay = BuildLayout(st, cat, m);
    const float hh = m.panel_header_h * s;
    const float row_h = m.mod_row_h * s;
    const float view_h = std::min(lay.content_h, (float)kMaxRows * row_h) * ps.collapse;
    const ImVec2 a = ps.pos;
    const ImVec2 b = V2(a.x + m.mod_panel_w * s, a.y + hh + view_h);
    const TextFont fn{f.label, f.row_px};
    const TextFont fs{f.small ? f.small : f.label, f.small_px};

    dl->AddRectFilled(V2(a.x - 1.0f * s, a.y - 1.0f * s), V2(b.x + 1.0f * s, b.y + 1.0f * s), c.line,
                      2.1f * s);
    dl->AddRectFilled(a, b, c.panel, m.radius * s);

    dl->AddRectFilled(a, V2(b.x, a.y + hh),
                      FadeColor(c.text, 0.025f * ps.header_hover + 0.02f * ps.header_press), m.radius * s,
                      ImDrawFlags_RoundCornersTop);
    DrawCatIcon(dl, ic, cat, V2(a.x + 9.0f * s, a.y + hh * 0.5f), ic.cat_px * 0.9f * s, c.accent, 1.0f * s);
    Text(dl, fn, V2(a.x + 19.0f * s, a.y + (hh - f.row_px) * 0.5f), c.text,
         Name(kCategories[cat].name, kCategories[cat].zh, st.lang));
    DrawGrip(dl, V2(b.x - 11.0f * s, a.y + hh * 0.5f), s, LerpCol(c.text_faint, c.text, ps.header_hover));
    dl->AddLine(V2(a.x, a.y + hh), V2(b.x, a.y + hh), c.line_soft, 1.0f * s);
    if (view_h <= 0.0f)
        return;

    const int base = ModuleBase(cat);
    dl->PushClipRect(V2(a.x, a.y + hh), V2(b.x, b.y), true);

    for (int ri = 0; ri < lay.nrows; ++ri) {
        const LayoutRow &r = lay.rows[ri];
        const float y = a.y + hh + r.y0 - ps.scroll;
        if (y + row_h < a.y + hh || y > b.y)
            continue;
        const ModuleState &ms = st.modules[base + r.row];
        const ImU32 bg = LerpCol(LerpCol(c.panel, IM_COL32(38, 38, 40, 255), ms.hover), c.module_on, ms.anim);
        dl->AddRectFilled(V2(a.x + 1.0f * s, y), V2(b.x - 1.0f * s, y + row_h), bg);
        dl->AddRectFilled(V2(a.x + s, y + s), V2(b.x - s, y + row_h - s),
                          FadeColor(c.text, ms.press * 0.035f));
        dl->AddRectFilled(V2(a.x + s, y + 2 * s), V2(a.x + 2.5f * s, y + row_h - 2 * s),
                          FadeColor(c.state_mark, ms.anim), s);
        const float badge_right = b.x - (ms.val_count > 0 ? 17.0f : 6.0f) * s;
        const float badge_left = badge_right - 22 * s;
        dl->PushClipRect(V2(a.x + 6 * s, y), V2(badge_left - 3 * s, y + row_h), true);
        Text(dl, fn, V2(a.x + 6.0f * s, y + (row_h - f.row_px) * 0.5f),
             LerpCol(c.module_off_text, c.module_on_text, ms.anim),
             Name(kCategories[cat].mods[r.row].name, kCategories[cat].mods[r.row].zh, st.lang));
        dl->PopClipRect();
        dl->AddRectFilled(V2(badge_left, y + 5 * s), V2(badge_right, y + row_h - 5 * s),
                          LerpCol(IM_COL32(45, 47, 52, 255), IM_COL32(4, 95, 70, 255), ms.anim), 2 * s);
        const char *status = st.lang == Lang::ZH ? (ms.on ? "已开" : "已关") : (ms.on ? "ON" : "OFF");
        const ImVec2 status_size = Measure(fs, status);
        Text(dl, fs, V2((badge_left + badge_right - status_size.x) * 0.5f, y + (row_h - f.small_px) * 0.5f),
             LerpCol(c.module_off_text, IM_COL32(236, 255, 248, 255), ms.anim), status);
        if (ms.val_count > 0)
            DrawDots(dl, V2(b.x - 9.0f * s, y + row_h * 0.5f), s,
                     LerpCol(c.module_off_text, c.module_on_text, ms.anim));
    }

    // 展开的设置项行：底色 #141414
    for (int vi = 0; vi < lay.nvals; ++vi) {
        const LayoutVal &v = lay.vals[vi];
        const float y = a.y + hh + v.y0 - ps.scroll;
        const float vh = v.y1 - v.y0;
        if (y + vh < a.y + hh || y > b.y)
            continue;
        const ModuleValues *mv = ValuesOf(cat, v.row);
        if (!mv || v.vi >= mv->count)
            continue;
        const ValueDef &vd = mv->vals[v.vi];
        const ModuleState &ms = st.modules[base + v.row];
        const ValueState &vs = st.values[ms.val_base + v.vi];

        dl->PushClipRect(V2(a.x, y), V2(b.x, a.y + hh + v.clip_end - ps.scroll), true);
        DrawTransition value_transition(dl, ms.expand);
        const float enabled = vd.kind == ValueDef::Bool ? vs.toggle : 0.0f;
        dl->AddRectFilled(
            V2(a.x + s, y), V2(b.x - s, y + vh),
            LerpCol(LerpCol(c.value_bg, c.nav_active, vs.hover * 0.65f), IM_COL32(17, 54, 43, 255), enabled));
        dl->AddRectFilled(V2(a.x + 3 * s, y + 3 * s), V2(a.x + 4.2f * s, y + vh - 3 * s),
                          FadeColor(c.state_mark, enabled), s);
        const float cy = y + vh * 0.5f;
        float label_right = b.x - 26.0f * s;
        if (vd.kind == ValueDef::Num) {
            char value[24];
            snprintf(value, sizeof(value), "%.1f", vs.f);
            label_right = b.x - 13.0f * s - Measure(fs, value).x;
        } else if (vd.kind == ValueDef::Mode && vd.nopts > 0) {
            label_right = b.x - 17.0f * s - Measure(fs, vd.opts[std::clamp(vs.i, 0, vd.nopts - 1)]).x;
        }
        dl->PushClipRect(V2(a.x + 9.0f * s, y), V2(std::max(a.x + 9.0f * s, label_right), y + vh), true);
        const float label_y = vd.kind == ValueDef::Num ? y + 4.0f * s : cy - f.small_px * 0.5f;
        Text(dl, fs, V2(a.x + 9 * s, label_y),
             LerpCol(c.module_off_text, IM_COL32(238, 255, 249, 255), enabled),
             Name(vd.name, vd.zh, st.lang));
        dl->PopClipRect();

        if (vd.kind == ValueDef::Bool) {
            DrawSwitch(dl, V2(b.x - 9 * s, cy), s, vs.toggle, vs.hover, vs.press, c);
        } else if (vd.kind == ValueDef::Mode) {
            const char *cur = (vd.nopts > 0) ? vd.opts[std::clamp(vs.i, 0, vd.nopts - 1)] : "";
            const ImVec2 tw = Measure(fs, cur);
            Text(dl, fs, V2(b.x - 13 * s - tw.x, cy - f.small_px * 0.5f + (1 - vs.change) * s),
                 FadeColor(c.text, 0.5f + 0.5f * vs.change), cur);
            const float cx = b.x - 9.0f * s;
            dl->AddLine(V2(cx - 2.0f * s, cy - 1.0f * s), V2(cx, cy + 1.4f * s), c.text_faint, 1.0f * s);
            dl->AddLine(V2(cx, cy + 1.4f * s), V2(cx + 2.0f * s, cy - 1.0f * s), c.text_faint, 1.0f * s);
        } else {
            char buf[24];
            snprintf(buf, sizeof(buf), "%.1f", vs.shown_value);
            const float ty = y + 4.0f * s;
            const ImVec2 tw = Measure(fs, buf);
            Text(dl, fs, V2(b.x - 9.0f * s - tw.x, ty), c.text_faint, buf);
            const float tx0 = a.x + 9.0f * s, tx1 = b.x - 9.0f * s;
            const float track_y = y + vh - 8.0f * s;
            const float t = (vd.mx - vd.mn) > 0.0001f ? (vs.shown_value - vd.mn) / (vd.mx - vd.mn) : 0.0f;
            const float kx = tx0 + (tx1 - tx0) * t;
            dl->AddRectFilled(V2(tx0, track_y), V2(tx1, track_y + 1.5f * s), c.track_off, 1.0f * s);
            dl->AddRectFilled(V2(tx0, track_y), V2(kx, track_y + 1.5f * s), c.accent, 1.0f * s);
            dl->AddCircleFilled(V2(kx, track_y + 0.75f * s), (2.5f + 0.3f * vs.press) * s, c.knob, 12);
        }
        dl->PopClipRect();
    }
    dl->PopClipRect();

    // 滚动条
    const float full = lay.content_h;
    const float view = view_h;
    if (full > view + 0.5f) {
        const float bar_h = std::min(view, std::max(6.0f * s, view * view / full));
        const float t =
            std::clamp(ps.scroll / std::max(1.0f, full - std::min(full, kMaxRows * row_h)), 0.0f, 1.0f);
        const float y = a.y + hh + t * (view - bar_h);
        dl->AddRectFilled(V2(b.x - 2.0f * s, y), V2(b.x - 1.0f * s, y + bar_h),
                          FadeColor(IM_COL32(70, 70, 72, 255), 0.6f + 0.4f * ps.scrollbar), 1.0f * s);
    }
}

// Mode 下拉弹层（下拉控件 的 popup）
void DrawValuePopup(ImDrawList *dl, const UiState &st, const Metrics &m, const Colors &c, const Fonts &f) {
    if (st.popup_draw_cat < 0 || st.popup_alpha <= 0.0001f)
        return;
    DrawTransition transition(dl, st.popup_alpha);
    const int cat = st.popup_draw_cat, row = st.popup_draw_row, value = st.popup_draw_value;
    const ModuleValues *mv = ValuesOf(cat, row);
    if (!mv || value < 0 || value >= mv->count)
        return;
    const ValueDef &vd = mv->vals[value];
    const float s = m.ui_scale;
    const float ih = 14.0f * s;
    const TextFont fs{f.small ? f.small : f.label, f.small_px};
    const ImVec2 a = st.popup_rect_a,
                 b = V2(st.popup_rect_b.x,
                        st.popup_rect_a.y + (st.popup_rect_b.y - st.popup_rect_a.y) * st.popup_alpha);
    dl->PushClipRect(a, b, true);

    dl->AddRectFilled(V2(a.x - 1.0f * s, a.y - 1.0f * s), V2(b.x + 1.0f * s, b.y + 1.0f * s), c.line,
                      2.0f * s);
    dl->AddRectFilled(a, b, c.panel, m.radius * s);

    const int base = ModuleBase(cat);
    const ModuleState &ms = st.modules[base + row];
    const int cur = st.values[ms.val_base + value].i;
    const float sy = a.y + ih * st.popup_selection;
    dl->AddRectFilled(V2(a.x, sy + 2 * s), V2(a.x + 1.2f * s, sy + ih - 2 * s), c.accent, s);
    for (int i = 0; i < vd.nopts; ++i) {
        const float y = a.y + ih * (float)i;
        const float hover = i < (int)st.popup_hovers.size() ? st.popup_hovers[i] : 0;
        dl->AddRectFilled(V2(a.x, y), V2(b.x, y + ih),
                          LerpCol(i == cur ? c.nav_active : c.panel, c.row_hover, hover * 0.65f));
        Text(dl, fs, V2(a.x + 5.0f * s, y + (ih - f.small_px) * 0.5f), i == cur ? c.text : c.text_dim,
             vd.opts[i]);
    }
    dl->PopClipRect();
}

// ── TextGUI 模块列表 ────────────────────────────────────────────────────
// 绘制：贴左边，每行「色条 + 名称 + 后缀」，带文本阴影与 alpha 淡入淡出
void DrawTextGui(ImDrawList *dl, const UiState &st, const Metrics &m, const Colors &c, const Fonts &f) {
    const float s = m.ui_scale * st.textgui_scale;
    const float px = m.font_px_row * m.ui_scale * st.textgui_scale;
    const float small = m.font_px_small * m.ui_scale * st.textgui_scale;
    const float row_h = TgRowHeight(m, st);
    const float bar_w = 2.5f * s;
    const float x = 6.0f * m.ui_scale;
    float y = 10.0f * m.ui_scale;

    std::vector<TgEntry> entries;
    BuildTgEntries(st, m, f, entries);

    ImFont *fnt = f.label ? f.label : ImGui::GetFont();
    ImFont *fsmall = f.small ? f.small : fnt;
    for (const TgEntry &e : entries) {
        const float a = std::min(1.0f, std::max(0.0f, e.alpha));
        DrawTransition motion(dl, 1.0f, 2.0f * s * (1 - a));
        const ImU32 bar = e.color ? e.color : c.accent;
        const int ba = (int)(255 * a);
        dl->AddRectFilled(V2(x, y + row_h * 0.5f - px * 0.45f), V2(x + bar_w, y + row_h * 0.5f + px * 0.45f),
                          (bar & 0x00FFFFFFu) | ((ImU32)ba << 24), 1.0f * s);
        const char *nm = Name(e.en, e.zh, st.lang);
        const ImVec2 tp(x + bar_w + 4.0f * s, y + (row_h - px) * 0.5f);
        if (st.textgui_shadow)
            dl->AddText(fnt, px, V2(tp.x + 1.0f * s, tp.y + 1.0f * s), IM_COL32(0, 0, 0, (int)(190 * a)), nm);
        dl->AddText(fnt, px, tp, IM_COL32(255, 255, 255, (int)(255 * a)), nm);
        if (e.suffix && *e.suffix) {
            const float sw = fnt->CalcTextSizeA(px, FLT_MAX, 0.0f, nm).x;
            // 基线对齐：同一字体两档字号时降部线性缩放，底对齐即基线对齐
            // （ImGui 1.92 移除了 ImFont::Ascent/FontSize，此写法跨 1.8x~1.92 一致）
            const ImVec2 sp(tp.x + sw + 4.0f * s, tp.y + (px - small));
            if (st.textgui_shadow)
                dl->AddText(fsmall, small, V2(sp.x + 1.0f * s, sp.y + 1.0f * s),
                            IM_COL32(0, 0, 0, (int)(170 * a)), e.suffix);
            dl->AddText(fsmall, small, sp, IM_COL32(210, 210, 210, (int)(235 * a)), e.suffix);
        }
        y += row_h;
    }
}

} // namespace

bool Draw(ImDrawList *dl, const UiState &st, const Metrics &m, const Colors &c, const Fonts &f,
          const Icons &ic) {
    if (!dl || !st.initialized)
        return false;
    if (st.show_textgui)
        DrawTextGui(dl, st, m, c, f);
    if (st.menu_visibility <= 0.0f)
        return st.show_textgui;
    const float progress = st.menu_visibility;
    const float opacity = progress * progress * (3.0f - 2.0f * progress);
    // HUD 已完成绘制，只对本次主菜单、分类与设置页的顶点应用统一透明度。
    DrawTransition transition(dl, opacity);
    DrawMenu(dl, st, m, c, f, ic);
    for (int oi = 0; oi < kCategoryCount; ++oi)
        DrawCategoryPanel(dl, st, st.order[oi], m, c, f, ic);
    if (st.show_settings)
        DrawSettings(dl, st.settings, m, c, f, st.lang);
    DrawValuePopup(dl, st, m, c, f);
    return true;
}

int GetInteractionRegions(const UiState &st, const Metrics &m, Rect *out, int max_count, const Fonts &fonts) {
    if (!out || max_count <= 0 || !st.initialized)
        return 0;
    const float s = m.ui_scale;
    int n = 0;
    if (st.visible) {
        const ImVec2 msz = MenuSize(m);
        out[n++] = {st.nav_pos.x, st.nav_pos.y, msz.x, msz.y};

        const float row_h = m.mod_row_h * s;
        for (int c = 0; c < kCategoryCount && n < max_count; ++c) {
            const PanelState &ps = st.panels[c];
            if (!ps.open && ps.appearance <= 0.01f)
                continue;
            const PanelLayout lay = BuildLayout(st, c, m);
            const float view_h = std::min(lay.content_h, (float)kMaxRows * row_h) * ps.collapse;
            out[n++] = {ps.pos.x, ps.pos.y, m.mod_panel_w * s, m.panel_header_h * s + view_h};
        }
        if ((st.popup_cat >= 0 || (st.popup_draw_cat >= 0 && st.popup_alpha > 0.01f)) && n < max_count) {
            out[n++] = {st.popup_rect_a.x, st.popup_rect_a.y, st.popup_rect_b.x - st.popup_rect_a.x,
                        st.popup_rect_b.y - st.popup_rect_a.y};
        }
        if (st.show_settings && n < max_count) {
            const ImVec2 size = PanelSize(m);
            out[n++] = {st.settings.panel_pos.x, st.settings.panel_pos.y, size.x, size.y};
        }
    }
    if (st.show_textgui && st.textgui_click_disable && n < max_count) {
        std::vector<TgEntry> entries;
        BuildTgEntries(st, m, fonts, entries);
        float right = 4.0f * s;
        for (const auto &e : entries)
            right = std::max(right, TgRight(e, st, m, fonts));
        if (!entries.empty())
            out[n++] = {4.0f * s, 10.0f * s, right - 4.0f * s,
                        TgRowHeight(m, st) * entries.size() + 2.0f * s * st.textgui_scale};
    }
    const float slop = m.touch_slop * s;
    for (int i = 0; i < n; ++i) {
        out[i].x -= slop;
        out[i].y -= slop;
        out[i].w += 2 * slop;
        out[i].h += 2 * slop;
    }
    return n;
}

// ── TextGUI 辅助 API ────────────────────────────────────────────────────
ModuleState *FindModule(UiState &st, const char *name) {
    for (int c = 0; c < kCategoryCount; ++c) {
        const int b = ModuleBase(c);
        for (int i = 0; i < kCategories[c].count; ++i)
            if (StrEq(kCategories[c].mods[i].name, name))
                return &st.modules[b + i];
    }
    return nullptr;
}

void SetModuleSuffix(UiState &st, const char *name, const char *suffix) {
    if (ModuleState *ms = FindModule(st, name))
        ms->suffix = suffix;
}

int GetTextGuiModules(const UiState &st, const Metrics &m, const Fonts &fonts, const char **out,
                      int max_count) {
    std::vector<TgEntry> entries;
    BuildTgEntries(st, m, fonts, entries);
    int n = 0;
    for (const TgEntry &e : entries) {
        if (n >= max_count)
            break;
        if (out)
            out[n] = e.en;
        ++n;
    }
    return (int)entries.size();
}

void HideInTextGui(UiState &st, const char *name, bool hide) {
    for (size_t i = 0; i < st.textgui_hidden.size(); ++i) {
        if (StrEq(st.textgui_hidden[i], name)) {
            if (!hide)
                st.textgui_hidden.erase(st.textgui_hidden.begin() + (long)i);
            return;
        }
    }
    if (hide && name)
        st.textgui_hidden.push_back(name);
}

} // namespace vapeui
