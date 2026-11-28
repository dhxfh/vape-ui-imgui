// vape_data.h — 由 tools/gen_data.py 生成（勿手改）
// 分类/模块表 + Client Settings 分区，均带英文与中文字段。
#pragma once
#include "vape_theme.h"

namespace vapeui {

enum class RowKind : unsigned char { Toggle, Slider, Dropdown, Action, Palette, PaletteReset, Divider };

struct Row {
    RowKind     kind = RowKind::Toggle;
    const char* label = "";
    const char* zh = nullptr;
    const char* const* options = nullptr;
    int         option_count = 0;
    float       vmin = 0.0f, vmax = 100.0f, vdef = 50.0f;
    int         idef = 0;
    bool        bdef = false;
    const char* action = "RESET";
};

inline Row MakeToggle(const char* l, const char* z, bool d) { Row r; r.kind = RowKind::Toggle; r.label = l; r.zh = z; r.bdef = d; return r; }
inline Row MakeSlider(const char* l, const char* z, float d, float mn, float mx) { Row r; r.kind = RowKind::Slider; r.label = l; r.zh = z; r.vdef = d; r.vmin = mn; r.vmax = mx; return r; }
inline Row MakeDropdown(const char* l, const char* z, const char* const* o, int n, int d) { Row r; r.kind = RowKind::Dropdown; r.label = l; r.zh = z; r.options = o; r.option_count = n; r.idef = d; return r; }
inline Row MakeAction(const char* l, const char* z, const char* t) { Row r; r.kind = RowKind::Action; r.label = l; r.zh = z; r.action = t; return r; }
inline Row MakePalette(const char* l, const char* z) { Row r; r.kind = RowKind::Palette; r.label = l; r.zh = z; return r; }
inline Row MakePaletteReset(const char* l, const char* z) { Row r; r.kind = RowKind::PaletteReset; r.label = l; r.zh = z; r.action = "RESET"; return r; }
inline Row MakeDivider() { Row r; r.kind = RowKind::Divider; return r; }

inline const char* const kLang[]      = { "English", "中文" };
inline const char* const kMovement[]  = { "None", "Slow", "Proper" };
inline const char* const kGuiStyle[]  = { "Vape", "Modern" };
inline const char* const kGuiScale[]  = { "Tiny", "Small", "Normal", "Large" };
inline const char* const kSearchBar[] = { "Rounded", "Square" };

inline const Row kSec0[] = {
    MakeToggle("Multi keybinding", "多键绑定", false),
    MakeToggle("Auto save", "自动保存", true),
    MakeToggle("Cache data", "缓存数据", true),
    MakeDropdown("Language", "语言", kLang, 2, 0),
    MakeAction("Reset current profile", "重置当前配置", "RESET"),
};

inline const Row kSec1[] = {
    MakeDivider(),
    MakeToggle("Lobby Check", "大厅检测", false),
    MakeToggle("Sanity Check", "状态自检", false),
    MakeToggle("Show NBT Tags", "显示 NBT 标签", false),
    MakeToggle("Health prediction", "生命预测", false),
    MakeToggle("Estimate Food", "估算食物回复", true),
    MakeToggle("Estimate Fall", "估算坠落伤害", true),
};

inline const Row kSec2[] = {
    MakeDropdown("Movement", "移动修正", kMovement, 3, 2),
    MakeToggle("3rd person aim view", "第三人称瞄准视角", false),
    MakeToggle("Aim indicator", "瞄准指示线", false),
    MakeToggle("Use Reach", "使用触及距离", false),
    MakeToggle("Use Hitboxes", "使用碰撞箱", false),
};

inline const Row kSec3[] = {
    MakeToggle("Blur background", "背景模糊", true),
    MakeToggle("Bind indicator", "按键提示", true),
    MakeToggle("Show tooltips", "显示提示", true),
    MakeToggle("Show legit mode", "显示合法模式", false),
    MakeSlider("Rainbow speed", "彩虹速度", 35.0f, 0.0f, 100.0f),
    MakeDropdown("GUI Style", "界面风格", kGuiStyle, 2, 0),
    MakeDropdown("GUI Scale", "界面缩放", kGuiScale, 4, 2),
    MakeDropdown("Search bar style", "搜索栏样式", kSearchBar, 2, 0),
};

inline const Row kSec4[] = {
    MakeSlider("Volume", "音量", 60.0f, 0.0f, 100.0f),
    MakeToggle("Muted", "静音", false),
};

inline const Row kSec5[] = {
    MakeToggle("Notifications", "总开关", true),
    MakeToggle("Toggle alerts", "开关提示", true),
    MakeToggle("Profile switch notifications", "配置切换提示", false),
    MakeToggle("Friend notifications", "好友提示", true),
};

inline const Row kSec6[] = {
    MakeToggle("GUI Theme", "界面主题", true),
    MakePaletteReset("", ""),
    MakePalette("Custom color", "自定义颜色"),
    MakeSlider("Saturation", "饱和度", 70.0f, 0.0f, 100.0f),
    MakeSlider("Volume", "音量", 45.0f, 0.0f, 100.0f),
    MakeToggle("Retard GUI", "简易界面", false),
};

struct Section { const char* name; const char* zh; const Row* rows; int count; };

inline const Section kSections[] = {
    { "General", "通用", kSec0, (int)(sizeof(kSec0)/sizeof(Row)) },
    { "Modules", "模块", kSec1, (int)(sizeof(kSec1)/sizeof(Row)) },
    { "Silent Aim", "静默瞄准", kSec2, (int)(sizeof(kSec2)/sizeof(Row)) },
    { "GUI", "界面", kSec3, (int)(sizeof(kSec3)/sizeof(Row)) },
    { "Sound", "声音", kSec4, (int)(sizeof(kSec4)/sizeof(Row)) },
    { "Notifications", "通知", kSec5, (int)(sizeof(kSec5)/sizeof(Row)) },
    { "GUI Theme", "界面主题", kSec6, (int)(sizeof(kSec6)/sizeof(Row)) },
};
inline const int kSectionCount = (int)(sizeof(kSections) / sizeof(Section));

inline float RowHeight(RowKind k, const Metrics& m) {
    switch (k) {
        case RowKind::Slider:       return m.row_slider_h;
        case RowKind::Divider:      return 6.0f;
        case RowKind::Palette:      return 18.0f;
        case RowKind::PaletteReset: return 22.0f;
        case RowKind::Toggle:       return m.row_toggle_h;
        default:                    return m.row_plain_h;
    }
}

enum class CatIcon : unsigned char { Combat, Render, Utility, World, Inventory };

inline CatIcon CategoryIconOf(int index) {
    static const CatIcon kIcons[] = { CatIcon::Combat, CatIcon::Render, CatIcon::Utility, CatIcon::World, CatIcon::Inventory };
    return (index >= 0 && index < 5) ? kIcons[index] : CatIcon::Utility;
}

struct ModuleDef { const char* name; const char* zh; const char* pinyin; bool on_by_default; };
struct CategoryDef { const char* name; const char* zh; const ModuleDef* mods; int count; };

inline const ModuleDef kCombatMods[] = {
    { "AimAssist", "瞄准辅助", "miaozhunfuzhu", true },
    { "AutoMace", "自动重锤", "zidongzhongchui", false },
    { "BlockHit", "格挡攻击", "gedanggongji", false },
    { "CrystalAura", "水晶光环", "shuijingguanghuan", false },
    { "HitFlick", "快速挥击", "kuaisuhuiji", false },
    { "HitSelect", "攻击筛选", "gongjishaixuan", false },
    { "JumpReset", "跳跃重置", "tiaoyuechongzhi", false },
    { "Reach", "触及距离", "chujujuli", false },
    { "ShieldBreaker", "破盾", "podun", false },
    { "SilentAura", "静默光环", "jingmoguanguan", false },
    { "Sprint", "自动疾跑", "zidongjipao", false },
    { "Triggerbot", "自动触发", "zidongchufa", false },
    { "WTap", "W 键重置", "wjianchongzhi", false },
};

inline const ModuleDef kRenderMods[] = {
    { "TextGUI", "功能列表", "gongnengliebiao", false },
    { "AntiDebuff", "负面清除", "fumianqingchu", false },
    { "Arrows", "箭矢提示", "jianshitishi", false },
    { "BedPlates", "床板提示", "chuangbantishi", false },
    { "Chams", "模型透视", "moxingtoushi", false },
    { "ESP", "实体透视", "shititoushi", false },
    { "Explosions", "爆炸提示", "baozhatishi", false },
    { "Fullbright", "全亮", "quanliang", false },
    { "Health", "生命显示", "shengmingxianshi", false },
    { "Indicators", "状态指示", "zhuangtaizhishi", false },
    { "ItemESP", "物品透视", "wupintoushi", false },
    { "NameTags", "名称标签", "mingchengbiaoqian", false },
    { "Search", "方块搜索", "fangkuaisousuo", false },
    { "SpawnerFinder", "刷怪笼定位", "shuguailongdingwei", false },
    { "StorageESP", "容器透视", "rongqitoushi", false },
    { "Tracers", "目标连线", "mubiaolianxian", false },
    { "Trajectories", "弹道预测", "dandaoyuce", false },
};

inline const ModuleDef kUtilityMods[] = {
    { "AntiFireball", "反火球", "fanhuoqiu", false },
    { "AutoAnchor", "自动重生锚", "zidongchongshengmao", false },
    { "AutoLadder", "自动攀爬", "zidongpanta", false },
    { "AutoPearl", "自动末影珍珠", "zidongmoyingzhenzhu", true },
    { "BackTrack", "回溯", "huisu", false },
    { "Benchmark", "性能基准", "xingnengjizhun", false },
    { "Blink", "拖影", "tuoying", false },
    { "Clutch", "极限自救", "jixianzijiu", false },
    { "FakeLag", "假延迟", "jiayanchi", false },
    { "HitSwap", "命中切换", "mingzhongqiehuan", false },
    { "KnockbackDelay", "击退延迟", "jituiyanchi", false },
    { "OutgoingPackets", "发包统计", "fabaotongji", false },
    { "Scaffold", "自动搭桥", "zidongdaqiao", false },
    { "TargetFilter", "目标过滤", "mubiaoguolv", false },
    { "Velocity", "击退抑制", "jituiyizhi", false },
};

inline const ModuleDef kWorldMods[] = {
    { "Anti-AFK", "反挂机", "fanguaji", false },
    { "AutoFish", "自动钓鱼", "zidongdiaoyu", false },
    { "AutoTool", "自动选工具", "zidongxuanggongju", false },
    { "BedBreaker", "自动拆床", "zidongchaichuang", false },
    { "Block-In", "自我围挡", "ziweiweidang", false },
    { "ChestSteal", "自动开箱", "zidongkaixiang", false },
    { "FastPlace", "快速放置", "kuaisufangzhi", false },
    { "Freecam", "自由视角", "ziyoushijiao", false },
    { "Knockback Test", "击退测试", "jituiceshi", false },
    { "MLG", "落地水", "luodishui", false },
    { "MurdererFinder", "凶手定位", "xiongshoudingwei", false },
    { "Parkour", "跑酷辅助", "paokufuzhu", false },
    { "PropHunt", "躲猫猫辅助", "duomaomaofuzhu", false },
    { "SafeWalk", "防跌落", "fangdieluo", false },
    { "Xray", "矿物透视", "kuangwutoushi", false },
};

inline const ModuleDef kInventoryMods[] = {
    { "ArmorSwitch", "自动换甲", "zidonghuanjia", false },
    { "AutoArmor", "自动穿甲", "zidongchuanjia", false },
    { "AutoHotbar", "快捷栏管理", "kuaijielanguanli", false },
    { "AutoTotem", "自动图腾", "zidongtuteng", false },
    { "InvCleaner", "背包清理", "beibaoqingli", false },
    { "InventoryFill", "快速填充", "kuaisutianchong", false },
    { "InventoryManager", "背包管理", "beibaoguanli", false },
    { "Refill", "自动补给", "zidongbuji", false },
    { "ThrowDebuff", "投掷净化", "touzhijinghua", false },
    { "Throwpot", "投掷药水", "touzhiyaoshui", false },
};

inline const CategoryDef kCategories[] = {
    { "Combat", "战斗", kCombatMods, (int)(sizeof(kCombatMods)/sizeof(ModuleDef)) },
    { "Render", "视觉", kRenderMods, (int)(sizeof(kRenderMods)/sizeof(ModuleDef)) },
    { "Utility", "实用", kUtilityMods, (int)(sizeof(kUtilityMods)/sizeof(ModuleDef)) },
    { "World", "世界", kWorldMods, (int)(sizeof(kWorldMods)/sizeof(ModuleDef)) },
    { "Inventory", "背包", kInventoryMods, (int)(sizeof(kInventoryMods)/sizeof(ModuleDef)) },
};
inline const int kCategoryCount = (int)(sizeof(kCategories) / sizeof(CategoryDef));

} // namespace vapeui
