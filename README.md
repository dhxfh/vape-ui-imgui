# vape-ui-imgui

Minecraft 客户端风格的 ClickGUI，用 Dear ImGui 的 `ImDrawList` 直接绘制，不依赖任何图形后端、平台窗口或文件系统。
适合做游戏悬浮层的界面层：调用方只需要提供 `ImGuiIO` 和一张字体纹理。

## 内容

- **菜单**：左侧常驻面板，分类入口 + MISC 分组 + 快捷行
- **分类面板**：每个分类一个独立面板，可拖动、点击置顶、右键折叠
- **模块行**：启用态用强调色填充；右侧展开该模块的设置项（开关 / 滑条 / 下拉）
- **设置页**：7 个分区，含彩虹条与重置
- **模块列表**：贴边竖排，色条 + 名称 + 后缀，支持淡入淡出与三种排序
- **中英切换**：全部文案双份（`Lang::EN` / `Lang::ZH`），中文排序按拼音

## 集成

```cpp
#include "vapeui/vape_ui.h"

vapeui::UiState  state;
vapeui::Metrics  metrics;   // metrics.ui_scale = 屏幕密度
vapeui::Colors   colors;
vapeui::Fonts    fonts;     // 你的 ImFont*

void Frame(ImDrawList* dl, ImGuiIO& io) {
    vapeui::InitState(state, metrics);          // 只需一次（内部有幂等判断）
    vapeui::Update(io, state, metrics, fonts);  // 处理触摸/鼠标
    vapeui::Draw(dl, state, metrics, colors, fonts);
}
```

绘制目标建议用 `ImGui::GetForegroundDrawList()`，不创建 ImGui 窗口，因此不会影响调用方原有布局。

## 字体

中文需要显式烘焙字形，且**不要**直接用 `GetGlyphRangesChineseFull()`（4096² 贴图，约 16 MB）。按实际用到的字符构建：

```cpp
ImFontGlyphRangesBuilder builder;
vapeui::CollectGlyphs(builder);          // 收集本库全部文案字符（约 300 字）
static ImVector<ImWchar> ranges;
builder.BuildRanges(&ranges);

ImFontConfig cfg; cfg.GlyphRanges = ranges.Data;
io.Fonts->AddFontFromFileTTF("/system/fonts/NotoSansCJK-Regular.ttc", 20.0f, &cfg);
```

## 触摸

`Update()` 读取 `io.MousePos` / `io.MouseDown`，与 ImGui 的常规输入一致。若宿主需要「只在界面区域内拦截触摸」，可用：

```cpp
vapeui::Rect regions[12];
int n = vapeui::GetInteractionRegions(state, metrics, regions, 12);
```

## 构建

```bash
cmake -B build -DIMGUI_DIR=/path/to/imgui
cmake --build build
```

得到静态库 `vapeui`。

## 尺寸基准

| 元素 | 逻辑单位 |
|---|---|
| 面板宽度 | 110 |
| 面板头部 | 18 |
| 模块行 | 110 × 20 |
| 设置页导航列 / 内容列 | 110 / 110 |
| 开关行 / 滑块行 | 15 / 25 |
| 开关轨道 | 12.5 × 7 |

所有尺寸乘以 `Metrics::ui_scale` 后得到像素值。

## 许可

MIT，见 `LICENSE`。
