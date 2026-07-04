# 交互系统设计文档

> 版本: 0.1 ｜ 目标：实现可扩展的 NPC 对话、静态对象交互、命令驱动的剧情流程

---

## 1. 概述

当前项目已有**自动触发**系统（玩家走到格子 → 触发门/出口/楼梯），通过 `TriggerComponent` + `TileOccupancyGrid` + `TeleportComponent` 实现。

本文档设计的是**A键交互**系统——玩家面朝目标按 A 键，触发可配置的命令序列（对话、给道具、设置标志位等）。

核心思想：**交互 = 可配置的命令序列，由一个引擎逐条消费**。不继承新类，只注册新命令。

---

## 2. 架构总览

```
                     ┌─────────────────────┐
                     │   InputManager      │
                     │ "interact" → J键     │
                     └──────────┬──────────┘
                                │ isActionPressed
                     ┌──────────▼──────────┐
                     │   IdleState         │
                     │  查面前格子 + A键     │
                     └──────────┬──────────┘
                                │ 有 InteractableComponent?
                     ┌──────────▼──────────┐
                     │ InteractableComponent│
                     │  持有 Cmd[] 命令列表   │
                     │  onInteract()        │
                     └──────────┬──────────┘
                                │
                     ┌──────────▼──────────┐
                     │  InteractionEngine   │
                     │  逐条执行命令          │
                     │  ┌─────────────────┐ │
                     │  │ TEXT  → DialogBox │ │
                     │  │ GIVE  → Inventory │ │
                     │  │ FLAG → GameFlags  │ │
                     │  │ ...               │ │
                     │  └─────────────────┘ │
                     └──────────┬──────────┘
                                │ 命令列表耗尽
                     ┌──────────▼──────────┐
                     │   InteractState     │
                     │  → 回到 IdleState    │
                     └─────────────────────┘


子系统依赖:

  InteractionEngine
  ├── DialogBox       (显示对话文字)
  ├── GameFlags       (读写全局标志位)
  ├── Inventory       (道具增删查)
  ├── SceneManager    (传送)
  └── ResourceManager (音效、贴图)
```

---

## 3. 核心模块设计

### 3.1 GameFlags — 全局状态

跨场景的持久状态存储。所有交互的条件分支和进度记忆都靠它。

```cpp
class GameFlags {
    std::unordered_map<std::string, bool> bools__;
    std::unordered_map<std::string, int>  ints__;

public:
    bool getBool(const std::string &key) const;
    void setBool(const std::string &key, bool value);
    int  getInt(const std::string &key) const;
    void setInt(const std::string &key, int value);
    bool has(const std::string &key) const;
};
```

**位置**：引擎层单例，`g_ctx` 或独立全局访问。

**典型用途**：
- `"has_pokedex"` = true → 博士跟你聊别的话题
- `"badge_count"` = 3 → 道馆门打开
- `"rival_defeated"` = true → 劲敌不在那个位置出现了

### 3.2 Inventory — 道具系统

交互命令 `GIVE_ITEM` / `TAKE_ITEM` / `HAS_ITEM` 的载体。

```cpp
class Inventory {
    struct Slot { std::string itemId; int count; };
    std::vector<Slot> items__;
    int money__ = 0;

public:
    bool addItem(const std::string &itemId, int count = 1);
    bool removeItem(const std::string &itemId, int count = 1);
    bool hasItem(const std::string &itemId) const;
    int  itemCount(const std::string &itemId) const;
    bool canAddItem(const std::string &itemId) const;  // 背包是否已满
    bool hasMoney(int amount) const;
    void addMoney(int amount);
    bool takeMoney(int amount);
};
```

### 3.3 DialogBox — 对话文字框

不是 GameObject 也不是 Component，是一个 UI 层的全局单例。

```cpp
class DialogBox {
    std::vector<std::string> lines__;       // 待显示的对话行
    int     currentLine__ = 0;
    int     charIndex__   = 0;              // 当前打字位置
    float   timer__       = 0.f;
    float   charDelay__   = 0.03f;          // 每字间隔(秒)
    bool    active__       = false;
    bool    lineComplete__ = false;         // 当前行打完字了?
    bool    pageComplete__ = false;         // 用户翻完所有行了?
    bool    instantMode__  = false;         // 是否跳过打字机效果

    SDL_FRect boxRect__;                    // 文字框区域
    Sprite   arrowIcon__;                   // 翻页提示箭头

public:
    void show(std::vector<std::string> lines);
    void handleInput();                     // A键：打字中→补全，打完→翻页
    void update(float dt);                  // 打字机计时
    void render();                          // 绘制背景框 + 文字 + 箭头
    bool isActive() const;
    bool isPageComplete() const;            // 所有行翻完，可以关闭了
};
```

**行为规则**：

| 状态 | 按 A 键 |
|------|--------|
| 正在打字 | 补全当前行（`charIndex__ = line.length()`） |
| 打完当前行，还有下一行 | 翻到下一行，开始打字 |
| 打完最后一行 | 设置 `pageComplete__ = true` |

**渲染细节**：
- 位置：屏幕底部，宽度占屏幕 90%，高度约占 4 行文字
- 背景：一个半透明白色矩形 + 深色边框，或九宫格贴图
- 文字：黑色或深色，逐字出现。用 `Renderer::drawText()` 渲染
- 翻页提示：右下角闪烁的箭头图标（`arrowIcon__`）

### 3.4 命令系统

#### 命令结构

```cpp
enum class CmdType {
    TEXT,           // 显示对话文字  params: { "lines": ["...", "..."] }
    GIVE_ITEM,      // 给玩家道具     params: { "item": "POTION", "count": 1 }
    TAKE_ITEM,      // 拿走道具       params: { "item": "KEY_CARD", "count": 1 }
    HAS_ITEM,       // 条件分支       params: { "item": "POKEBALL", "then": 5, "else": 0 }
    SET_FLAG,       // 设标志位       params: { "flag": "door_opened", "value": true }
    CHECK_FLAG,     // 条件分支       params: { "flag": "has_badge", "then": 3, "else": 0 }
    PLAY_ANIM,      // 播放动画       params: { "target": "npc_oak", "anim": "wave" }
    PLAY_SOUND,     // 播放音效       params: { "sound": "item_get" }
    WAIT,           // 等待           params: { "duration": 1.5 }
    TELEPORT,       // 传送           params: { "scene": "house1", "x": 5, "y": 3 }
    HEAL_POKEMON,   // 回复宝可梦     params: {}
    TRADE,          // 商店购物       params: { "item": "POTION", "cost": 200 }
    EXIT,           // 结束交互       params: {}
};

struct Cmd {
    CmdType     type;
    Json::Value params;
};

using CmdList = std::vector<Cmd>;
```

#### 条件分支（CHECK_FLAG / HAS_ITEM）

`"then"` 和 `"else"` 不是布尔值，而是**跳到命令列表的第几条**：

```json
{
    "onInteract": [
        { "type": "CHECK_FLAG", "flag": "met_oak",
          "then": 5, "else": 1 },
        { "type": "TEXT", "lines": ["Hi! I'm Professor Oak!"] },
        { "type": "GIVE_ITEM", "item": "POKEDEX" },
        { "type": "SET_FLAG", "flag": "met_oak" },
        { "type": "EXIT" },
        { "type": "TEXT", "lines": ["How's your Pokedex coming along?"] },
        { "type": "EXIT" }
    ]
}
```

if `met_oak` 为 true → 跳到索引 5（说第二句），否则顺序执行 1~4（初次见面）。

#### 命令注册表

每种命令类型对应一个处理函数：

```cpp
using CmdHandler = std::function<void(InteractionContext&, const Cmd&)>;

class CmdRegistry {
    std::unordered_map<CmdType, CmdHandler> handlers__;

public:
    void registerCmd(CmdType type, CmdHandler handler);
    CmdHandler getHandler(CmdType type) const;
};
```

注册示例：

```cpp
registry.registerCmd(CmdType::TEXT, [](InteractionContext &ctx, const Cmd &cmd) {
    auto lines = parseStringArray(cmd.params["lines"]);
    ctx.dialogBox.show(lines);
    ctx.waitForDialog = true;  // 暂停命令推进，等对话框翻完
});

registry.registerCmd(CmdType::GIVE_ITEM, [](InteractionContext &ctx, const Cmd &cmd) {
    bool ok = ctx.inventory.addItem(cmd.params["item"].asString(),
                                     cmd.params.get("count", 1).asInt());
    std::string msg = ok ? "Obtained " + cmd.params["item"].asString() + "!"
                         : "Bag is full...";
    ctx.dialogBox.show({ msg });
    ctx.waitForDialog = true;
});

registry.registerCmd(CmdType::SET_FLAG, [](InteractionContext &ctx, const Cmd &cmd) {
    ctx.gameFlags.setBool(cmd.params["flag"].asString(),
                           cmd.params["value"].asBool());
    // 无 UI 阻塞，直接推进下一条
});
```

### 3.5 InteractionEngine — 命令执行引擎

核心状态机，逐条消费命令列表。

```cpp
class InteractionEngine {
    CmdList          program__;          // 当前执行的命令列表
    int              pc__ = 0;           // Program Counter（当前命令索引）
    bool             running__ = false;
    bool             waitingForDialog__ = false;
    InteractionContext *ctx__ = nullptr;

public:
    void start(CmdList program, InteractionContext &ctx);
    void update(float dt);
    void onDialogComplete();             // 对话框翻完时回调
    bool isRunning() const;
};
```

**`update()` 逻辑**：

```
if !running__ → return
if waitingForDialog__ → return (等 DialogBox 翻完)
if pc__ >= program__.size() → running__ = false; return (脚本结束)

cmd = program__[pc__]

if cmd.type == CHECK_FLAG:
    flag = ctx.gameFlags.getBool(cmd.params["flag"])
    pc__ = flag ? cmd.params["then"].asInt() : cmd.params["else"].asInt() ?: pc__+1
    return  // 分支命令不产生副作用，直接跳转

if cmd.type == HAS_ITEM:
    has = ctx.inventory.hasItem(cmd.params["item"].asString())
    pc__ = has ? cmd.params["then"].asInt() : cmd.params["else"].asInt() ?: pc__+1
    return

if cmd.type == TEXT:
    ctx.dialogBox.show(parseLines(cmd.params["lines"]))
    waitingForDialog__ = true
    pc__++
    return

// 其他立即执行命令
handler = registry.getHandler(cmd.type)
handler(ctx, cmd)
pc__++
```

**`onDialogComplete()` — 对话框翻完时调用**：

```
waitingForDialog__ = false
// update() 会在下一帧自动执行下一条命令
```

### 3.6 InteractionContext — 上下文

命令处理器需要的所有外部依赖，打包在一个结构体里传入：

```cpp
struct InteractionContext {
    GameObject    *player;
    GameObject    *npc;          // 当前交互的 NPC
    Inventory     *inventory;
    GameFlags     *gameFlags;
    DialogBox     *dialogBox;
    SceneManager  *sceneManager;
    CmdRegistry   *cmdRegistry;
    TileOccupancyGrid *grid;
};
```

### 3.7 InteractableComponent — 挂在对象上

```cpp
class InteractableComponent : public Component {
    CmdList onInteract__;           // 主要交互脚本
    bool    triggered__ = false;    // 本次已触发（防重入）

public:
    InteractableComponent(CmdList script);

    void onInteract(GameObject *player);  // 启动交互
    CmdList const &script() const;
};
```

---

## 4. 玩家状态机变更

### 4.1 InteractState

```cpp
class InteractState : public State {
    GameObject *target__;

public:
    InteractState(PlayerComponent *player, GameObject *target);

    void enter() override;
    std::unique_ptr<State> handleInput() override;
    std::unique_ptr<State> update(float dt) override;
    void exit() override;
};
```

| 方法 | 行为 |
|------|------|
| `enter()` | `target->getComponent<InteractableComponent>()->onInteract(player)`，启动命令引擎 |
| `handleInput()` | 转发给 `DialogBox::handleInput()`（翻页、补全文字）。不处理方向键 |
| `update()` | `InteractionEngine::update(dt)` |
| `exit()` | 恢复玩家朝向等 |

### 4.2 IdleState 新增交互检测

在 `IdleState::handleInput()` 方向键检查**之前**加：

```cpp
if (input.isActionPressed("interact")) {
    auto frontPos = playerPos + directionToVec2(direction) * TILE_SIZE;
    auto obj = grid.at(frontPos).object;
    if (obj) {
        auto interactable = obj->getComponent<InteractableComponent>();
        if (interactable) {
            return std::make_unique<InteractState>(player__, obj);
        }
    }
}
```

### 4.3 Config 新增键位

```cpp
{ "interact", "j" }      // A键用 J，或用空格/回车
{ "cancel",  "k" }       // B键（预留，对话中快速跳过等）
```

---

## 5. TileMapLoader 集成

### 5.1 Tiled 自定义属性：`Interactable`

在 `.tmj` 中为 NPC/静态对象添加自定义属性：

```json
{
    "name": "Interactable",
    "type": "class",
    "propertytype": "Interactable",
    "value": {
        "onInteract": [
            { "type": "TEXT", "lines": ["Hi there!", "Welcome!"] },
            { "type": "EXIT" }
        ]
    }
}
```

### 5.2 TileMapLoader 解析

在 `loadObjectProperties()` 中新增分支：

```cpp
if (propertyName == "Interactable") {
    auto script = parseCmdList(value["onInteract"]);
    _Obj.addComponent<InteractableComponent>(script);
}
```

`parseCmdList` 将 JSON 数组转换为 `CmdList`：

```cpp
CmdList parseCmdList(const Json::Value &jsonArr) {
    CmdList list;
    for (auto &item : jsonArr) {
        Cmd cmd;
        cmd.type   = parseCmdType(item["type"].asString());
        cmd.params = item;
        list.push_back(std::move(cmd));
    }
    return list;
}
```

字符串类型名 → 枚举的映射表（`CmdRegistry` 内部维护或独立 `std::unordered_map<std::string, CmdType>`）。

---

## 6. 完整交互流程示例

### NPC：博士初次见面

```json
{
    "onInteract": [
        { "type": "CHECK_FLAG", "flag": "met_oak", "then": 7, "else": 1 },
        { "type": "TEXT", "lines": [
            "Hello there! Welcome to the world of Pokémon!",
            "My name is Oak. People call me the Pokémon Prof."
        ]},
        { "type": "TEXT", "lines": [
            "This world is inhabited by creatures called Pokémon.",
            "Now, I have a favor to ask of you."
        ]},
        { "type": "GIVE_ITEM", "item": "POKEDEX", "count": 1 },
        { "type": "TEXT", "lines": ["This is a Pokédex. Use it well!"] },
        { "type": "SET_FLAG", "flag": "met_oak" },
        { "type": "EXIT" },
        { "type": "TEXT", "lines": ["How's your Pokédex coming along?"] },
        { "type": "EXIT" }
    ]
}
```

命令流执行：

```
Frame 1: CHECK_FLAG met_oak → false → pc=1
Frame 2: TEXT "Hello there!..." → DialogBox.show → waitingForDialog=true
Frame 3~N: DialogBox 打字/翻页
Frame N+1: 翻完最后一行 → onDialogComplete → pc=2
Frame N+2: TEXT "This world..." → DialogBox.show → waitingForDialog
...
Frame M+1: GIVE_ITEM POKEDEX → 背包添加 → 弹"获得了 Pokedex!" → waitingForDialog
...
Frame K+1: SET_FLAG met_oak = true
Frame K+2: EXIT → 结束，回到 IdleState
```

---

## 7. 系统集成点

### 7.1 g_ctx 新增

```cpp
class Context {
    // 现有成员 ...
    GameFlags    *gameFlags__;
    Inventory    *inventory__;
    DialogBox    *dialogBox__;
    InteractionEngine *interactionEngine__;
};
```

### 7.2 GameApp::init() 初始化顺序

```
1. 初始化 SDL
2. 初始化 ResourceManager (含 FontManager)
3. 初始化 Renderer
4. 初始化 GameFlags
5. 初始化 Inventory
6. 初始化 CmdRegistry (注册所有命令处理器)
7. 初始化 InteractionEngine
8. 初始化 DialogBox
9. 创建 Context (传入以上所有)
```

### 7.3 GameApp::run() 主循环新增

```cpp
void GameApp::run() {
    while (isRunning__) {
        inputManager__->update();
        if (inputManager__->isShouldQuit()) break;

        sceneManager__->handleInput();
        camera__->update();
        gameClock__->update();
        float dt = gameClock__->getDeltaTime();

        physicalEngine__->update(dt);

        // --- 新增：交互引擎更新 ---
        interactionEngine__->update(dt);
        dialogBox__->update(dt);

        sceneManager__->update(dt);
        renderManager__->render();

        // --- 新增：DialogBox 在最上层渲染 ---
        if (dialogBox__->isActive()) {
            dialogBox__->render();
        }
    }
}
```

---

## 8. 数据流图（一次 TEXT → GIVE_ITEM → EXIT 执行）

```
TIME ──────────────────────────────────────────────────────►

[IdleState]  [InteractState]                            [IdleState]
     │            │                                          ▲
     │            │ enter()                                  │
     │            ├─► Interactable.onInteract()              │
     │            │   └─► InteractionEngine.start(program)    │
     │            │                                          │
     │            │ update(dt)                               │
     │            ├─► InteractionEngine.update(dt)           │
     │            │   ├─ TEXT → DialogBox.show(lines)        │
     │            │   │         waitingForDialog = true       │
     │            │   │                                      │
     │            │ handleInput()                            │
     │            ├─► DialogBox.handleInput()  ← A键翻页     │
     │            │   └─► pageComplete → onDialogComplete()  │
     │            │                                          │
     │            │ update(dt)                               │
     │            ├─► InteractionEngine.update(dt)           │
     │            │   ├─ GIVE_ITEM → Inventory.addItem()     │
     │            │   │              DialogBox.show("获得XX") │
     │            │   └─ waitingForDialog = true              │
     │            │                                          │
     │            │ handleInput() + update()                 │
     │            │ └─► onDialogComplete()                   │
     │            │    └─► InteractionEngine.update()        │
     │            │        ├─ EXIT → running = false          │
     │            │        └─► return std::make_unique<IdleState>
     │            │                                          │
```

---

## 9. 与其他系统的关系

### 9.1 与 Sequence 的关系

`InteractionEngine` 和 `Sequence` 本质上是同一类东西——**命令执行器**。区别：

| | Sequence | InteractionEngine |
|------|---------|---------|
| 触发 | 代码中显式设置 | 玩家按 A 键 |
| 命令源 | C++ lambda 硬编码 | JSON 数据驱动 |
| 暂停条件 | `wait(seconds)` / `when(condition)` | `waitForDialog`（等玩家翻页） |
| 嵌套 | 一个 Sequence 操作一个场景 | 一个引擎消费一个脚本 |

**建议**：`InteractionEngine` 初期独立实现，后续可以把 `Sequence` 的内部逻辑重构为使用同一套命令推进机制。

### 9.2 与 TileOccupancyGrid 的关系

交互检测使用 Grid 的 `at()` 查询：

```cpp
// 查面前一格
auto frontPos = currentPos + directionToVec2(dir) * TILE_SIZE;
auto &cell = grid.at(frontPos);
auto target = cell.object;
```

如果面前没有对象（`cell.object == nullptr`），不触发任何交互。这与"对话墙角 NPC"或"隔着柜台和店员说话"的场景一致。

### 9.3 与现有 TriggerComponent / TeleportComponent 的关系

这些继续保留不变。`TriggerComponent` 处理**自动触发**（走进格子），`InteractableComponent` 处理**手动触发**（按 A 键）。

一个对象可以同时有两种组件——比如一个 NPC，你走进他面前按 A 可以对话（`InteractableComponent`），同时如果你试图穿过他，碰撞格子也会让你停下（`CollisionComponent` + Grid 的 `isSolid`）。

---

## 10. 子任务拆分（建议实现顺序）

| 序号 | 任务 | 依赖 | 工作量 |
|------|------|------|------|
| 1 | 新增 `GameFlags` 类 | 无 | 小 |
| 2 | 新增 `Inventory` 类 | 无 | 中 |
| 3 | 新增 `CmdType` 枚举 + `Cmd` 结构体 + JSON 解析 | 无 | 小 |
| 4 | 新增 `CmdRegistry`（命令注册 + 字符串→枚举映射） | 3 | 中 |
| 5 | 实现 `DialogBox`（背景框 + 打字机 + 翻页） | 无 | 中 |
| 6 | 新增 `InteractionEngine`（命令推进 + 条件分支） | 3,4,5 | 中 |
| 7 | 新增 `InteractableComponent` | 3 | 小 |
| 8 | 新增 `InteractState` | 5,6,7 | 小 |
| 9 | 改动 `IdleState`：加交互键检测 | 7,8 | 小 |
| 10 | 改动 `Config`：加 `"interact"` 键位 | 无 | 小 |
| 11 | 改动 `TileMapLoader`：解析 `Interactable` 属性 | 3,7 | 中 |
| 12 | 改动 `Context` / `GameApp`：串联所有新系统 | 1~11 | 中 |

---

## 11. 后续扩展方向

### 11.1 新命令类型

只需三步：
1. 在 `CmdType` 枚举加一个值
2. 在 `CmdRegistry` 里注册处理函数
3. 在 JSON 解析的字符串→枚举映射表里加条目

零代码改动即可新命令在 Tiled 地图中使用。

### 11.2 复杂条件表达式

当前 `CHECK_FLAG` 只支持单条件。后续可升级为 `EVAL`：

```json
{ "type": "EVAL",
  "expr": "has_flag.met_oak and item.rare_candy >= 3",
  "then": 8, "else": 0 }
```

用一个简单的表达式解析器即可。

### 11.3 Lua / 外部脚本

当命令列表太长或逻辑太复杂，可将 JSON 脚本替换为 Lua：

```lua
function onInteract(ctx)
    if ctx:hasFlag("met_oak") then
        ctx:showText("How's your Pokedex?")
    else
        ctx:showText("Hello! I'm Professor Oak!")
        ctx:giveItem("POKEDEX")
        ctx:setFlag("met_oak")
    end
end
```

`InteractionEngine` 的实现不变，只需把 JSON 命令列表的 `update()` 替换为调用 Lua 函数，或两者并存。

### 11.4 可视化脚本编辑器

命令系统用 JSON 表达，天然适合搭配可视化编辑器（类似 RPG Maker 的事件编辑器）。

---

## 12. 文件清单

```
src/
├── engine/
│   ├── core/
│   │   ├── GameFlags.h / .cpp              ← 新增
│   │   ├── CmdRegistry.h / .cpp            ← 新增
│   │   └── InteractionEngine.h / .cpp       ← 新增
│   ├── ui/
│   │   └── DialogBox.h / .cpp              ← 新增
│   └── interaction/
│       └── CmdTypes.h                      ← 新增 (枚举 + Cmd 结构)
├── game/
│   ├── component/
│   │   └── InteractableComponent.h / .cpp  ← 重写（现有空壳）
│   ├── player/
│   │   └── state/
│   │       └── InteractState.h / .cpp       ← 新增
│   └── system/
│       └── Inventory.h / .cpp              ← 新增
```
