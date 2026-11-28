// vape_values.h — 模块设置项定义（英文 + 中文），由数据脚本生成
// ValueDef 同时保留英文名与中文名，运行时按 Lang 选择。
#pragma once

namespace vapeui {

struct ValueDef {
    enum Kind : unsigned char { Bool, Num, Mode };
    Kind        kind;
    const char* name;   // 英文（源码字符串）
    const char* zh;     // 中文
    const char* unit;
    float       mn, def, mx;
    const char* const* opts;
    int         nopts;
};

struct ModuleValues { const char* module; const ValueDef* vals; int count; };

inline const ValueDef kVals0[] = {
    { ValueDef::Bool, "Require mouse down", "需按住鼠标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Aim vertically", "垂直瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Strafe increase", "侧移增幅", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Check block break", "检测破坏方块", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Break blocks whitelist", "破坏白名单", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals1[] = {
    { ValueDef::Bool, "Stun slam", "眩晕猛击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Aim", "瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Attack", "攻击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Auto unequip Elytra", "自动脱鞘翅", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Re-equip Elytra", "重新穿鞘翅", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals2[] = {
    { ValueDef::Bool, "Require mouse down", "需按住鼠标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Ignore manual block", "忽略手动放置", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals3[] = {
    { ValueDef::Bool, "Blink", "拖影", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Randomize offset", "随机偏移", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Strafe invert", "侧移反转", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Select hits", "选择命中", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Angle", "角度", "deg", 0.0f, 90.0f, 360.0f, nullptr, 0 },
};

inline const ValueDef kVals4[] = {
    { ValueDef::Num, "Chance", "概率", "%", 0.0f, 90.0f, 100.0f, nullptr, 0 },
};

inline const ValueDef kVals5[] = {
    { ValueDef::Bool, "Only when targeting", "仅瞄准时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Water check", "水面检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals6[] = {
    { ValueDef::Bool, "Misplace", "错位放置", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Disadvantage", "劣势时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Vertical check", "垂直检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Only while sprinting", "仅疾跑时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Disable in water", "水中禁用", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals7[] = {
    { ValueDef::Bool, "Double click", "双击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Swap delay", "切换延迟", "ticks", 0.0f, 0.0f, 10.0f, nullptr, 0 },
    { ValueDef::Num, "Swap back delay", "换回延迟", "ticks", 1.0f, 2.0f, 10.0f, nullptr, 0 },
};

inline const ValueDef kVals8[] = {
    { ValueDef::Bool, "Require mouse down", "需按住鼠标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Disable on death", "死亡后禁用", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show target", "显示目标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Switch", "切换", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Break blocks", "破坏方块", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals9[] = {
    { ValueDef::Bool, "Cancel Invis", "解除隐身", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals10[] = {
    { ValueDef::Bool, "Select first hit", "选择首个命中", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Require mouse down", "需按住鼠标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Ignore activation click", "忽略激活点击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Air crits", "空中暴击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Shield check", "盾牌检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals11[] = {
    { ValueDef::Bool, "Select hits", "选择命中", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Release delay", "松开延迟", "", 0.0f, 0.0f, 500.0f, nullptr, 0 },
    { ValueDef::Num, "Re-press delay", "重按延迟", "", 0.0f, 0.0f, 500.0f, nullptr, 0 },
};

inline const ValueDef kVals12[] = {
    { ValueDef::Bool, "Remove Nausea", "清除反胃", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Remove Blindness", "清除失明", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Remove Slowness", "清除缓慢", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Remove Effects", "清除效果", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals13[] = {
    { ValueDef::Bool, "Show Distance", "显示距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Scale Opacity", "缩放透明度", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals14[] = {
    { ValueDef::Bool, "Show distance", "显示距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals15[] = {
    { ValueDef::Bool, "Hide Bots", "隐藏机器人", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Colored", "着色", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Color Behind Walls", "穿墙着色", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals16[] = {
    { ValueDef::Bool, "Invisibles", "隐身目标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Enemy Only", "仅敌人", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Priority Only", "仅优先", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Enemies List Only", "仅敌对列表", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Hide Bots", "隐藏机器人", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Hitbox", "碰撞箱", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals17[] = {
    { ValueDef::Bool, "Blast ring", "爆炸环", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals18[] = {
    { ValueDef::Bool, "Fade", "淡出", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals19[] = {
    { ValueDef::Bool, "Show Distance", "显示距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show Arrows", "显示箭矢", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show Pearls", "显示珍珠", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show Potions", "显示药水", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show Eggs", "显示鸡蛋", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show Snowballs", "显示雪球", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals20[] = {
    { ValueDef::Bool, "Distance", "距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Group Items", "物品分组", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Auto Scale", "自动缩放", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Whitelist Only", "仅白名单", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals21[] = {
    { ValueDef::Bool, "Ignore Invisibles", "忽略隐身", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Auto Scale", "自动缩放", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Hide bots", "隐藏机器人", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Players", "渲染玩家", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Health", "生命值", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Distance", "距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals22[] = {
    { ValueDef::Bool, "Only caves", "仅洞穴", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Use tracers", "使用连线", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals23[] = {
    { ValueDef::Bool, "Show distance", "显示距离", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals24[] = {
    { ValueDef::Bool, "Outline open", "开箱描边", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Chests", "渲染箱子", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Trapped Chests", "渲染陷阱箱", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Enderchests", "渲染末影箱", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Hopper", "渲染漏斗", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Furnace", "渲染熔炉", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals25[] = {
    { ValueDef::Bool, "Enemy Only", "仅敌人", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Enemies List Only", "仅敌对列表", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Players", "渲染玩家", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Mobs", "渲染生物", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Render Animals", "渲染动物", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Distance Check", "距离检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals26[] = {
    { ValueDef::Bool, "Ghost Bow Charge", "幽灵拉弓", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals27[] = {
    { ValueDef::Bool, "Double anchor", "双重锚定", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Safe anchor", "安全锚点", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Explosion item whitelist", "爆炸物品白名单", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Aim assist", "瞄准辅助", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Aim speed", "瞄准速度", "", 1.0f, 12.0f, 15.0f, nullptr, 0 },
};

inline const ValueDef kVals28[] = {
    { ValueDef::Bool, "On lethal fall", "致命坠落时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "On more than x blocks", "超过方块数时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Return to last slot", "返回上一槽位", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Reset angle", "重置角度", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show ladder count", "显示梯子数", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals29[] = {
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Vertical check", "垂直检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Aim speed", "瞄准速度", "", 0.1f, 5.0f, 15.0f, nullptr, 0 },
    { ValueDef::Num, "Distance limit", "距离上限", "m", 0.0f, 6.0f, 10.0f, nullptr, 0 },
    { ValueDef::Num, "Angle limit", "角度限制", "", 30.0f, 180.0f, 360.0f, nullptr, 0 },
};

inline const ValueDef kVals30[] = {
    { ValueDef::Num, "Test Amount", "测试数量", "", 1.0f, 5.0f, 10.0f, nullptr, 0 },
};

inline const ValueDef kVals31[] = {
    { ValueDef::Bool, "Breadcrumbs", "路径回放", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Spawn fake", "生成假目标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Auto send", "自动发送", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Send threshold", "发送阈值", "", 0.0f, 50.0f, 100.0f, nullptr, 0 },
};

inline const ValueDef kVals32[] = {
    { ValueDef::Bool, "On void", "虚空时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "On lethal fall", "致命坠落时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "On more than x blocks", "超过方块数时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Allow staircase up", "允许阶梯上行", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Show block count", "显示方块数", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals33[] = {
    { ValueDef::Bool, "Limit to items", "限制到物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Maces", "重锤", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Smash only", "仅猛击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Breach maces", "破甲重锤", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Density maces", "密度重锤", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Stun slam", "眩晕猛击", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals34[] = {
    { ValueDef::Bool, "Water check", "水面检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals35[] = {
    { ValueDef::Bool, "Log to file", "写入日志", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Interactions", "交互次数", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Placements", "放置次数", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals36[] = {
    { ValueDef::Bool, "Block count", "方块数量", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Pitch check", "俯仰检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Blacklist", "黑名单", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Whitelist", "白名单", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Pitch", "俯仰角", " ", 0.0f, 45.0f, 90.0f, nullptr, 0 },
};

inline const ValueDef kVals37[] = {
    { ValueDef::Bool, "Only when targeting", "仅瞄准时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Water check", "水面检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Kite mode", "风筝模式", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Always Kite", "持续风筝", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Horizontal", "水平", "%", 0.0f, 90.0f, 100.0f, nullptr, 0 },
    { ValueDef::Num, "Vertical", "垂直", "%", 0.0f, 100.0f, 100.0f, nullptr, 0 },
};

inline const ValueDef kVals38[] = {
    { ValueDef::Bool, "Recast caught", "接住重抛", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Recast ground", "落地重抛", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Refill rods", "补充鱼竿", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals39[] = {
    { ValueDef::Bool, "Swap weapon", "切换武器", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Instant swap", "立即切换", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Swap back", "换回", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Require mouse down", "需按住鼠标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Only while sneaking", "仅潜行时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Swap to delay", "切入延迟", "ms", 0.0f, 50.0f, 500.0f, nullptr, 0 },
};

inline const ValueDef kVals40[] = {
    { ValueDef::Bool, "Check in menu", "菜单内检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Best only", "仅最优", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Keep open", "保持开启", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Shuffle", "洗牌", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals41[] = {
    { ValueDef::Bool, "Allow Interacting", "允许交互", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Move Fake", "移动假动作", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Spawn Fake", "生成假目标", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Speed", "速度", "", 1.0f, 3.0f, 5.0f, nullptr, 0 },
    { ValueDef::Num, "Vertical Speed", "垂直速度", "", 1.0f, 3.0f, 5.0f, nullptr, 0 },
};

inline const ValueDef kVals42[] = {
    { ValueDef::Bool, "On at least X damage", "达到伤害时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "On lethal fall", "致命坠落时", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Pick up water", "拾取水", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent aim", "静默瞄准", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Use buckets", "使用水桶", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Use cobwebs", "使用蜘蛛网", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals43[] = {
    { ValueDef::Bool, "Direction Check", "方向检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals44[] = {
    { ValueDef::Num, "Delay", "延迟", "", 0.0f, 100.0f, 200.0f, nullptr, 0 },
};

inline const ValueDef kVals45[] = {
    { ValueDef::Bool, "Open inventory", "打开背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Inventory only", "仅背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Check durability", "检测耐久", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Drop equipped", "丢弃已装备", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Combat check", "战斗检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals46[] = {
    { ValueDef::Bool, "Open Inventory", "打开背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Delay", "延迟", "", 0.0f, 110.0f, 300.0f, nullptr, 0 },
};

inline const ValueDef kVals47[] = {
    { ValueDef::Bool, "Open inventory", "打开背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Silent open", "静默开箱", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Close inventory", "关闭背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Inventory only", "仅背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Random slot", "随机槽位", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Extra randomization", "额外随机", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals48[] = {
    { ValueDef::Bool, "Best Items", "最优物品", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Remove Negative Potions", "清除负面药水", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Remove Food", "清除食物效果", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Open Inventory", "打开背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Inventory Only", "仅背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals49[] = {
    { ValueDef::Num, "CPS", "点击速度", "", 1.0f, 15.0f, 20.0f, nullptr, 0 },
};

inline const ValueDef kVals50[] = {
    { ValueDef::Bool, "Open inventory", "打开背包", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Combat check", "战斗检测", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals51[] = {
    { ValueDef::Bool, "Vertical", "垂直", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Scatter", "散开", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Hotbar clear", "清空快捷栏", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
};

inline const ValueDef kVals52[] = {
    { ValueDef::Bool, "Harming", "伤害药水", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Weakness", "虚弱", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Poison", "中毒", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Slowness", "缓慢", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Scroll", "滚动", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Scroll delay", "滚动延迟", "ms", 0.0f, 100.0f, 200.0f, nullptr, 0 },
};

inline const ValueDef kVals53[] = {
    { ValueDef::Bool, "Scroll", "滚动", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Random", "随机", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Bool, "Throw bowls", "投掷碗", "", 0.0f, 0.0f, 0.0f, nullptr, 0 },
    { ValueDef::Num, "Scroll delay", "滚动延迟", "ms", 0.0f, 100.0f, 200.0f, nullptr, 0 },
};

inline const ModuleValues kModuleValues[] = {
    { "AimAssist", kVals0, (int)(sizeof(kVals0)/sizeof(ValueDef)) },
    { "AutoMace", kVals1, (int)(sizeof(kVals1)/sizeof(ValueDef)) },
    { "BlockHit", kVals2, (int)(sizeof(kVals2)/sizeof(ValueDef)) },
    { "HitFlick", kVals3, (int)(sizeof(kVals3)/sizeof(ValueDef)) },
    { "HitSelect", kVals4, (int)(sizeof(kVals4)/sizeof(ValueDef)) },
    { "JumpReset", kVals5, (int)(sizeof(kVals5)/sizeof(ValueDef)) },
    { "Reach", kVals6, (int)(sizeof(kVals6)/sizeof(ValueDef)) },
    { "ShieldBreaker", kVals7, (int)(sizeof(kVals7)/sizeof(ValueDef)) },
    { "SilentAura", kVals8, (int)(sizeof(kVals8)/sizeof(ValueDef)) },
    { "Sprint", kVals9, (int)(sizeof(kVals9)/sizeof(ValueDef)) },
    { "Triggerbot", kVals10, (int)(sizeof(kVals10)/sizeof(ValueDef)) },
    { "WTap", kVals11, (int)(sizeof(kVals11)/sizeof(ValueDef)) },
    { "AntiDebuff", kVals12, (int)(sizeof(kVals12)/sizeof(ValueDef)) },
    { "Arrows", kVals13, (int)(sizeof(kVals13)/sizeof(ValueDef)) },
    { "BedPlates", kVals14, (int)(sizeof(kVals14)/sizeof(ValueDef)) },
    { "Chams", kVals15, (int)(sizeof(kVals15)/sizeof(ValueDef)) },
    { "ESP", kVals16, (int)(sizeof(kVals16)/sizeof(ValueDef)) },
    { "Explosions", kVals17, (int)(sizeof(kVals17)/sizeof(ValueDef)) },
    { "Fullbright", kVals18, (int)(sizeof(kVals18)/sizeof(ValueDef)) },
    { "Indicators", kVals19, (int)(sizeof(kVals19)/sizeof(ValueDef)) },
    { "ItemESP", kVals20, (int)(sizeof(kVals20)/sizeof(ValueDef)) },
    { "NameTags", kVals21, (int)(sizeof(kVals21)/sizeof(ValueDef)) },
    { "Search", kVals22, (int)(sizeof(kVals22)/sizeof(ValueDef)) },
    { "SpawnerFinder", kVals23, (int)(sizeof(kVals23)/sizeof(ValueDef)) },
    { "StorageESP", kVals24, (int)(sizeof(kVals24)/sizeof(ValueDef)) },
    { "Tracers", kVals25, (int)(sizeof(kVals25)/sizeof(ValueDef)) },
    { "Trajectories", kVals26, (int)(sizeof(kVals26)/sizeof(ValueDef)) },
    { "AutoAnchor", kVals27, (int)(sizeof(kVals27)/sizeof(ValueDef)) },
    { "AutoLadder", kVals28, (int)(sizeof(kVals28)/sizeof(ValueDef)) },
    { "AutoPearl", kVals29, (int)(sizeof(kVals29)/sizeof(ValueDef)) },
    { "Benchmark", kVals30, (int)(sizeof(kVals30)/sizeof(ValueDef)) },
    { "Blink", kVals31, (int)(sizeof(kVals31)/sizeof(ValueDef)) },
    { "Clutch", kVals32, (int)(sizeof(kVals32)/sizeof(ValueDef)) },
    { "HitSwap", kVals33, (int)(sizeof(kVals33)/sizeof(ValueDef)) },
    { "KnockbackDelay", kVals34, (int)(sizeof(kVals34)/sizeof(ValueDef)) },
    { "OutgoingPackets", kVals35, (int)(sizeof(kVals35)/sizeof(ValueDef)) },
    { "Scaffold", kVals36, (int)(sizeof(kVals36)/sizeof(ValueDef)) },
    { "Velocity", kVals37, (int)(sizeof(kVals37)/sizeof(ValueDef)) },
    { "AutoFish", kVals38, (int)(sizeof(kVals38)/sizeof(ValueDef)) },
    { "AutoTool", kVals39, (int)(sizeof(kVals39)/sizeof(ValueDef)) },
    { "ChestSteal", kVals40, (int)(sizeof(kVals40)/sizeof(ValueDef)) },
    { "Freecam", kVals41, (int)(sizeof(kVals41)/sizeof(ValueDef)) },
    { "MLG", kVals42, (int)(sizeof(kVals42)/sizeof(ValueDef)) },
    { "SafeWalk", kVals43, (int)(sizeof(kVals43)/sizeof(ValueDef)) },
    { "ArmorSwitch", kVals44, (int)(sizeof(kVals44)/sizeof(ValueDef)) },
    { "AutoArmor", kVals45, (int)(sizeof(kVals45)/sizeof(ValueDef)) },
    { "AutoHotbar", kVals46, (int)(sizeof(kVals46)/sizeof(ValueDef)) },
    { "AutoTotem", kVals47, (int)(sizeof(kVals47)/sizeof(ValueDef)) },
    { "InvCleaner", kVals48, (int)(sizeof(kVals48)/sizeof(ValueDef)) },
    { "InventoryFill", kVals49, (int)(sizeof(kVals49)/sizeof(ValueDef)) },
    { "InventoryManager", kVals50, (int)(sizeof(kVals50)/sizeof(ValueDef)) },
    { "Refill", kVals51, (int)(sizeof(kVals51)/sizeof(ValueDef)) },
    { "ThrowDebuff", kVals52, (int)(sizeof(kVals52)/sizeof(ValueDef)) },
    { "Throwpot", kVals53, (int)(sizeof(kVals53)/sizeof(ValueDef)) },
};

inline const ModuleValues* FindModuleValues(const char* name) {
    for (const auto& mv : kModuleValues) {
        const char* a = mv.module; const char* b = name;
        while (*a && *a == *b) { ++a; ++b; }
        if (*a == 0 && *b == 0) return &mv;
    }
    return nullptr;
}

} // namespace vapeui
