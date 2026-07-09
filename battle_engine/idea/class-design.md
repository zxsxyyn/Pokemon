# 核心类设计

## 一、类型与能力系统

### Type

```cpp
enum class Type {
    NORMAL, FIRE, WATER, ELECTRIC, GRASS, ICE, FIGHTING,
    POISON, GROUND, FLYING, PSYCHIC, BUG, ROCK, GHOST,
    DRAGON, DARK, STEEL, FAIRY
};

// 属性克制表：二维数组 [攻击方][防守方]
// 0=无效, 0.5=抵抗, 1=普通, 2=克制
class TypeEffectiveness {
public:
    static double multiplier(Type attack, Type defense);
    static double multiplier(Type attack, Type defense1, Type defense2); // 双属性
};
```

### Stat（能力）

```cpp
enum class Stat { HP, ATK, DEF, SPA, SPD, SPE };
enum class AccuracyStat { ACC, EVA };

// -6 ~ +6 阶段对应的乘数
// 正向: 2/2, 3/2, 4/2, 5/2, 6/2, 7/2, 8/2
// 反向: 2/2, 2/3, 2/4, 2/5, 2/6, 2/7, 2/8
double statStageMultiplier(int stage);
double accStageMultiplier(int stage);
```

### StatBlock（能力值集合）

```cpp
struct StatBlock {
    int atk, def, spa, spd, spe; // 不含 HP（HP 单独处理）

    StatBlock operator+(const StatBlock&) const;
    StatBlock& operator+=(const StatBlock&);
};
```

---

## 二、宝可梦类

### 核心思路：静态模板 + 动态实例

- **SpeciesData**：种族级模板（所有小火龙共用）
- **Pokemon**：个体实例（包含 IV/EV/性格/当前状态/注册的监听器等）

### SpeciesData（种族模板）

```cpp
struct SpeciesData {
    SpeciesId id;
    std::string name;
    Type type1;
    Type type2;             // None 表示单属性
    int baseHP;
    int baseAtk, baseDef, baseSpA, baseSpD, baseSpe;
    AbilityId abilities[3]; // 0=普特1, 1=普特2, 2=梦特
    int height, weight;     // 影响部分招式伤害
    // ... 进化链、蛋组等（战斗引擎可暂不需要）
};
```

### Nature（性格）

```cpp
enum class Nature {
    HARDY, LONELY, BRAVE, ADAMANT, NAUGHTY,
    BOLD, DOCILE, RELAXED, IMPISH, LAX,
    TIMID, HASTY, SERIOUS, JOLLY, NAIVE,
    MODEST, MILD, QUIET, BASHFUL, RASH,
    CALM, GENTLE, SASSY, CAREFUL, QUIRKY
};

struct NatureModifier {
    Stat buffed;   // +10%
    Stat nerfed;   // -10%
};
```

### Pokemon（个体实例）

```cpp
class Pokemon {
public:
    // ============ 静态引用 ============
    const SpeciesData& species;

    // ============ 个体值 (0~31) ============
    int ivHP, ivAtk, ivDef, ivSpA, ivSpD, ivSpe;

    // ============ 努力值 (0~252) ============
    int evHP, evAtk, evDef, evSpA, evSpD, evSpe;

    // ============ 性格 ============
    Nature nature;

    // ============ 等级 ============
    int level;

    // ============ 动态状态 ============
    int currentHP;
    int currentPPMax;        // 当前 PP 最大值（受道具影响）—— 不，这是 per-move 的，下面讲

    // ============ 能力阶段 (-6 ~ +6) ============
    int atkStage, defStage, spaStage, spdStage, speStage;
    int accStage, evaStage;

    // ============ 特性 ============
    AbilityId currentAbility; // 哪个特性槽（可以是换来的）

    // ============ 持有道具 ============
    ItemId heldItem;

    // ============ 招式 ============
    MoveSlot moves[4];

    // ============ 状态 ============
    StatusCondition status;           // NONE / BURN / POISON / TOXIC / SLEEP / PARALYSIS / FREEZE
    int statusCounter;                // 睡眠剩余回合、剧毒计数等

    // ============ 易变状态 ============
    bool confused;     int confuseCounter;
    bool infatuated;
    bool flinched;
    bool protected;             // 守住
    bool endure;
    bool substitute;   int substituteHP;
    bool leechSeed;
    bool cursed;
    bool taunted;      int tauntCounter;
    // ... 根据需要继续扩充

    // ============ 计算属性（缓存计算结果） ============
    int maxHP() const;
    StatBlock rawStats() const;      // 面板能力值（不含阶段修正）
    StatBlock effectiveStats() const; // 面板能力值 × 阶段修正
    int statValue(Stat stat) const;

    // ============ 战场生命周期 ============
    void onEnterField(EventBus& bus); // 上场时：注册特性、道具的监听器
    void onLeaveField(EventBus& bus); // 下场时：注销所有自身的监听器

    // ============ 实用方法 ============
    void applyDamage(int dmg);
    void heal(int amount);
    void changeStatStage(Stat stat, int delta);
    void applyStatus(StatusCondition status);
    void cureStatus();
    bool hasType(Type type) const;
    bool isFainted() const;

private:
    BattleListenerId listenerBase__;   // 记录自身注册的监听器，用于批量注销
    // ...
};
```

### 能力值计算公式

```cpp
int Pokemon::maxHP() const {
    if (species.baseHP == 1) return 1; // 脱壳忍者
    int base = (2 * species.baseHP + ivHP + evHP / 4) * level / 100;
    return base + level + 10; // 实际公式
}

int calcStat(int base, int iv, int ev, int level, Nature nature,
             Stat stat, bool isHP = false) {
    int raw = (2 * base + iv + ev / 4) * level / 100;
    if (isHP) return raw + level + 10;     // HP
    raw += 5;                               // 其他能力 +5
    // 性格修正
    double natureMultiplier = 1.0;
    // ... 查 NatureModifier 表
    return int(raw * natureMultiplier);
}
```

### MoveSlot（招式槽）

```cpp
struct MoveSlot {
    const MoveData* data;     // 招式模板（共享指针）
    int currentPP;
    int maxPP;                // 基础PP + PP提升药修正
    int ppUps;                // 0~3

    bool hasPP() const { return currentPP > 0; }
    void consumePP(int amount = 1);

    // 实际最大 PP = 基础PP * (1 + 0.2 * ppUps)
    void recalcMaxPP();
};
```

---

## 三、招式类

### 核心思路：静态模板 + 效果链

招式不继承、不使用虚函数。每个招式是 `MoveData`（静态数据）+ 一个有序的效果链 `MoveEffect`。

```cpp
enum class MoveCategory { PHYSICAL, SPECIAL, STATUS };

enum class MoveTarget {
    SINGLE_ADJACENT,     // 单体邻近（默认）
    SELF,                // 自身
    ALL_ADJACENT,        // 全体邻近（地震）
    ALL_ADJACENT_FOE,    // 敌方全体（冲浪 第六代前）
    ALL_FOE,             // 敌方全体
    OWN_SIDE,            // 己方全场（光墙）
    FOE_SIDE,            // 对方全场（撒菱）
    RANDOM_FOE,          // 随机敌方（逆鳞）
    ALL,                 // 全场（灭亡之歌）
    ALLY,                // 队友
    ALLY_OR_SELF,        // 自身或队友
};
```

### MoveEffect（招式效果）

每个招式由一个或多个 **效果块** 顺序执行。每个效果块是一个 tag + params 的数据结构：

```cpp
enum class MoveEffectType {
    DAMAGE,           // 造成伤害
    FIXED_DAMAGE,     // 固定伤害（龙之怒、黑夜魔影）
    LEVEL_DAMAGE,     // 等级相关伤害（地球上投、黑夜魔影）
    STATUS,           // 赋予主要异常状态（电磁波→麻痹）
    VOLATILE_STATUS,  // 赋予易变状态（怪异光→混乱）
    FLINCH,           // 畏缩
    STAT_CHANGE,      // 目标能力变化（叫声→攻击-1）
    SELF_STAT_CHANGE, // 自身能力变化（剑舞→攻击+2）
    HEAL,             // 回复HP（回复量、百分比）
    DRAIN,            // 吸血/吸蓝（造成伤害后回复比例）
    RECOIL,           // 反伤（造成伤害的比例）
    CRASH_DAMAGE,     // 弹跳/飞翔失败时的坠落伤害
    WEATHER,          // 改变天气
    TERRAIN,          // 改变场地
    PROTECT,          // 保护类（守住、看穿、尖刺防守...）
    SET_SUBSTITUTE,   // 替身
    SWITCH,           // 强制换人（吹飞、吼叫）
    TRAP,             // 困住目标（火焰漩涡、潮旋）
    DISABLE,          // 封印招式
    HAZE,             // 黑雾（重置所有能力变化）
    MIST,             // 白雾（防止能力下降）
    HEAL_BELL,        // 治愈铃声
    LOCK_ON,          // 锁定
    OHKO,             // 一击必杀
    MULTI_HIT,        // 连续攻击（2~5次）
    TWO_TURN,         // 蓄力回合（飞翔、挖洞）
    CUSTOM,           // 自定义效果（回调函数处理特殊招式）
};
```

### MoveEffect 参数设计

```cpp
struct MoveEffect {
    MoveEffectType type;

    // 不同效果类型使用不同的参数字段（union/variant 或都用可选字段）
    int chance;              // 触发概率 (0~100)，100 表示必定触发
    int power;               // 覆盖默认威力（如固定威力技）
    int amount;              // 数值（回复量、伤害量、阶段变化量等）
    int turns;               // 持续时间
    Stat stat;               // 影响的属性
    int stages;              // 属性变化阶段数
    StatusCondition status;  // 异常状态类型
    Type weather;            // 天气类型
    Type terrain;            // 场地类型
    double ratio;            // 比率（如反伤 1/3）
    Target targetOverride;   // 覆盖招式默认目标

    // 自定义回调（仅 CUSTOM 类型使用）
    std::function<bool(BattleContext&)> customCallback;
};
```

### MoveData（招式模板）

```cpp
struct MoveData {
    MoveId id;
    std::string name;
    Type type;
    MoveCategory category;
    MoveTarget target;
    int basePower;           // 0 表示变化技
    int accuracy;            // 0 表示必中
    int basePP;
    int priority;            // 先制度
    int minHits;             // 连续攻击最少次数
    int maxHits;             // 连续攻击最多次数
    bool makesContact;       // 接触类招式
    bool isSound;            // 声音类招式（可穿透替身）
    bool isPunch;            // 拳类招式（铁拳加成）
    bool isBite;             // 咬类招式（强壮之颚加成）
    bool ignoresProtect;     // 无视保护
    bool ignoresSubstitute;  // 无视替身
    bool snatchable;         // 可被抢夺
    bool mirrorable;         // 可被镜面反射模仿

    double criticalHitRate;  // 会心基础概率（默认 1/24，集气类 ×4）

    std::vector<MoveEffect> effects;   // 效果链（按顺序执行）

    // 描述文字（给玩家看）
    std::string description;
};
```

### 招式效果链执行

```cpp
void executeMove(const MoveData& move, BattleContext& ctx) {
    for (auto& effect : move.effects) {
        if (ctx.moveCanceled) break;

        switch (effect.type) {
        case MoveEffectType::DAMAGE:
            executeDamage(move, effect, ctx);
            break;
        case MoveEffectType::STATUS:
            executeStatus(effect, ctx);
            break;
        case MoveEffectType::STAT_CHANGE:
            executeStatChange(effect, ctx);
            break;
        case MoveEffectType::DRAIN:
            executeDrain(effect, ctx);
            break;
        case MoveEffectType::CUSTOM:
            effect.customCallback(ctx);
            break;
        // ... 其他类型
        }

        // 如果效果导致目标濒死，停止后续效果
        if (ctx.target() && ctx.target().isFainted()) {
            break;
        }
    }
}
```

### 招式数据示例（JSON）

```json
{
  "id": "THUNDERBOLT",
  "name": "十万伏特",
  "type": "ELECTRIC",
  "category": "SPECIAL",
  "target": "SINGLE_ADJACENT",
  "basePower": 90,
  "accuracy": 100,
  "basePP": 15,
  "priority": 0,
  "makesContact": false,
  "effects": [
    { "type": "DAMAGE" },
    {
      "type": "STATUS",
      "chance": 10,
      "status": "PARALYSIS"
    }
  ]
}
```

```json
{
  "id": "DRACO_METEOR",
  "name": "流星群",
  "type": "DRAGON",
  "category": "SPECIAL",
  "target": "SINGLE_ADJACENT",
  "basePower": 130,
  "accuracy": 90,
  "basePP": 5,
  "priority": 0,
  "makesContact": false,
  "effects": [
    { "type": "DAMAGE" },
    {
      "type": "SELF_STAT_CHANGE",
      "chance": 100,
      "stat": "SPA",
      "stages": -2
    }
  ]
}
```

```json
{
  "id": "THUNDER_WAVE",
  "name": "电磁波",
  "type": "ELECTRIC",
  "category": "STATUS",
  "target": "SINGLE_ADJACENT",
  "basePower": 0,
  "accuracy": 90,
  "basePP": 20,
  "priority": 0,
  "effects": [
    {
      "type": "STATUS",
      "chance": 100,
      "status": "PARALYSIS"
    }
  ]
}
```

---

## 四、特性类

### 核心思路：纯事件监听器

特性不实现任何虚函数，只是一个 **注册行为** 的描述。复杂特性（如变身、画皮）可以用 CUSTOM 回调。

```cpp
enum class AbilityTrigger {
    ALWAYS,           // 始终生效（如魔法防守：伤害计算时始终修正）
    ON_SWITCH_IN,     // 上场时触发一次
    ON_HIT,           // 被命中后触发
    ON_FAINT,         // 濒死后触发
    ON_STAT_DROP,     // 能力被降低时触发
    ON_STATUS,        // 获得异常状态时触发
    ON_WEATHER_CHANGE,// 天气改变时触发
};

struct AbilityHook {
    BattleEvent event;                    // 绑定到哪个事件
    int priority;                         // 事件内优先级
    AbilityTrigger trigger;
    std::function<void(EventContext&)> callback;

    // 可选：激活条件
    std::function<bool(const Pokemon&)> condition; // 什么情况下生效（hp < 1/3 等）
};
```

### AbilityData（特性模板）

```cpp
struct AbilityData {
    AbilityId id;
    std::string name;
    std::string description;
    std::vector<AbilityHook> hooks;
};
```

### 特性示例

```cpp
// 威吓
{
    .id = AbilityId::INTIMIDATE,
    .name = "威吓",
    .hooks = {
        { BattleEvent::OnSwitchIn,
          priority: 200,
          trigger: ON_SWITCH_IN,
          condition: nullptr,  // 没有特殊条件
          callback: [](auto& ctx) {
              // 降低对方物攻
              ctx.bus.dispatch<StatChangeRequest>(
                  ctx.target, Stat::ATK, -1, ctx.source);
          },
        }
    }
}

// 猛火
{
    .id = AbilityId::BLAZE,
    .name = "猛火",
    .hooks = {
        { BattleEvent::OnDamageCalc,
          priority: 400,
          trigger: ALWAYS,
          condition: [](const Pokemon& p) {
              return p.currentHP <= p.maxHP() / 3;
          },
          callback: [](auto& ctx) {
              if (ctx.move.type == Type::FIRE && ctx.source == ctx.owner) {
                  ctx.finalDamage = int(ctx.finalDamage * 1.5);
              }
          },
        }
    }
}
```

---

## 五、道具类

### 核心思路：与特性几乎相同，但多一个"消耗"机制

```cpp
enum class ItemCategory {
    HELD,            // 持有道具（被动）
    BERRY,           // 树果（满足条件时消耗）
    BATTLE_ITEM,     // 战斗用道具（一次性消耗）
    KEY_ITEM,        // 关键道具（战斗无关）
    MEGA_STONE,      // 超进化石
    Z_CRYSTAL,       // Z 纯晶
};

struct ItemHook {
    BattleEvent event;
    int priority;
    std::function<bool(EventContext&)> callback;
    bool consumeAfterUse = false;  // 是否使用后消耗
};

struct ItemData {
    ItemId id;
    std::string name;
    ItemCategory category;
    std::vector<ItemHook> hooks;
};
```

### 道具示例

```cpp
// 气势披带
{
    .id = ItemId::FOCUS_SASH,
    .name = "气势披带",
    .category = Held,
    .hooks = {
        { BattleEvent::OnDamageCalc,
          priority: MAX - 1,
          consumeAfterUse: true,
          condition: [](const Pokemon& p) { return p.currentHP == p.maxHP(); },
          callback: [](auto& ctx) {
              if (ctx.finalDamage >= ctx.target.currentHP) {
                  ctx.finalDamage = ctx.target.currentHP - 1;
              }
          },
        }
    }
}
```

---

## 六、状态类

```cpp
enum class StatusCondition { NONE, SLEEP, POISON, TOXIC, BURN, PARALYSIS, FREEZE };

struct StatusEffect {
    StatusCondition id;
    std::string name;

    // 注册到 EventBus 的监听器
    std::vector<AbilityHook> hooks;   // 复用 Hook 结构

    // 持续类状态特有
    int minDuration;   // 最短回合（睡眠 1~3）
    int maxDuration;   // 最长回合

    // 进入状态时执行一次
    std::function<void(Pokemon&)> onInflict;
    // 离开状态时执行一次
    std::function<void(Pokemon&)> onCure;
};
```

### 状态示例

```cpp
// 灼伤
StatusEffect BURN = {
    .id = StatusCondition::BURN,
    .name = "灼伤",
    .hooks = {
        { BattleEvent::OnResidual,
          priority: 100,
          callback: [](auto& ctx) {
              int dmg = ctx.owner.maxHP() / 16;
              ctx.owner.applyDamage(dmg);
          },
        },
        { BattleEvent::OnDamageCalc,
          priority: 300,
          callback: [](auto& ctx) {
              // 灼伤：使用物攻招式时伤害减半
              if (ctx.source == ctx.owner
                  && ctx.move.category == MoveCategory::PHYSICAL) {
                  ctx.finalDamage = ctx.finalDamage / 2;
              }
              // 特性毅力已由特性自身修改，不在此处理
          },
        },
    },
    .onCure = [](Pokemon& p) {
        // 根性特性的宝可梦离开灼伤时，重新计算面板
        // （由特性自行处理，此为空）
    },
};
```

```cpp
// 麻痹
StatusEffect PARALYSIS = {
    .id = StatusCondition::PARALYSIS,
    .name = "麻痹",
    .hooks = {
        { BattleEvent::OnBeforeMove,
          priority: 100,
          callback: [](auto& ctx) {
              if (random() % 4 == 0) { // 25% 概率
                  ctx.cancelled = true;
                  ctx.log("因麻痹而无法行动！");
              }
          },
        },
    },
    .onInflict = [](Pokemon& p) {
        p.changeStatStage(Stat::SPE, -1); // 速度减半（实际是计算时 × 0.5）
    },
};
```

---

## 七、BattleContext（战斗上下文）

```cpp
struct BattleContext {
    BattleState& state;            // 全局战斗状态
    EventBus& bus;                 // 事件总线
    Pokemon* source;               // 当前行动方
    Pokemon* target;               // 当前目标（可能为多目标遍历中的当前目标）
    const MoveData* move;          // 当前招式
    int slotIndex;                 // 当前执行中的主动位置（双打用）
    bool moveCanceled;             // 招式被中途取消

    // 日志接口
    void log(const std::string& message);

    // 实用方法
    Pokemon& getPokemon(int side, int slot);
    bool isWeather(WeatherType w);
    bool isTerrain(TerrainType t);
    int sideOf(Pokemon& p);        // 返回 0 或 1
    bool isAlly(Pokemon& a, Pokemon& b);
};
```

---

## 八、BattleState（全局战斗状态）

```cpp
struct BattleState {
    // 双方队伍
    std::array<Pokemon*, 6> team[2];       // 每方最多 6 只

    // 当前场上宝可梦
    std::array<Pokemon*, 1> active;     // 单打 2 只（[0] 我方, [1] 对方）

    // 天气 / 场地
    WeatherType weather;
    int weatherTurns;
    TerrainType terrain;
    int terrainTurns;

    // 戏法空间
    int trickRoomTurns;

    // 入场钉子
    bool stealthRock[2];
    int spikesLayers[2];       // 0~3
    int toxicSpikeCount[2];    // 0=无, 1=普通毒, 2=剧毒

    // 墙壁
    int reflectTurns[2];
    int lightScreenTurns[2];
    int auroraVeilTurns[2];

    // 其他
    int turnCount;
    EventBus eventBus;
};
```

---

## 九、整体类图

```
┌──────────────┐     ┌──────────────┐     ┌──────────────┐
│  SpeciesData │     │   MoveData   │     │  AbilityData │
│  (template)  │     │  (template)  │     │  (template)  │
├──────────────┤     ├──────────────┤     ├──────────────┤
│ name         │     │ name         │     │ name         │
│ types[2]     │     │ type         │     │ hooks[]      │
│ baseStats    │     │ category     │     └──────────────┘
│ abilities[3] │     │ basePower    │
│ height/weight│     │ accuracy     │     ┌──────────────┐
│ ...          │     │ priority     │     │   ItemData   │
└──────┬───────┘     │ target       │     │  (template)  │
       │             │ effects[]    │     ├──────────────┤
       │ 1:1         │ ...          │     │ name         │
       │             └──────┬───────┘     │ category     │
┌──────┴───────┐            │ 0..1        │ hooks[]      │
│   Pokemon    │            │             │ consumable   │
│  (instance)  │◄───────────┘             └──────────────┘
├──────────────┤
│ &species     │     ┌──────────────┐
│ iv[6]        │     │  MoveSlot    │     ┌──────────────┐
│ ev[6]        │     ├──────────────┤     │   EventBus   │
│ nature       │     │ *data        │────►│──────────────┤
│ level        │     │ currentPP    │     │ subscribe()  │
│ currentHP    │     │ maxPP        │     │ unsubscribe()│
│ moves[4]     │────►│ ppUps        │     │ dispatch()   │
│ ability      │     └──────────────┘     └──────┬───────┘
│ item         │                                  │
│ status       │     ┌──────────────┐             │
│ statStages   │     │ BattleState  │             │
│ volatile[]   │     ├──────────────┤             │
├──────────────┤     │ teams[2][6]  │             │
│ onEnterField│     │ active[]     │             │
│ onLeaveField│     │ weather      │             │
│ ...          │     │ terrain     │             │
└──────────────┘     │ hazards      │             │
                     │ eventBus ────┼─────────────┘
                     │ turnCount    │
                     └──────────────┘
```

---

## 十、关键生命周期

### 宝可梦上场流程

```
1. onEnterField(bus) 被调用
2. 注册特性监听器：
   for (auto& hook : abilityData.hooks) {
       bus.subscribe(hook.event, hook.priority, Ability, this, hook.callback);
   }
3. 如果有道具，注册道具监听器
4. 如果已有异常状态，注册状态监听器
5. dispatch OnSwitchIn(bus)
   → 特性 hook 在此触发（威吓、降雨…）
6. 如果设置了入场钉子，在 OnSwitchIn 中处理
```

### 宝可梦离场流程

```
1. dispatch OnSwitchOut(bus)   // 再生力、自然回复等
2. unsubscribeByOwner(this)    // 一次性注销特性、道具、状态的所有监听器
3. 清除易变状态（混乱、着迷等，但钉子伤害在入场时判定）
```

### 战斗回合流程

```
1. dispatch OnTurnStart
2. 双方选择行动（选招/换人/使用道具）
3. dispatch OnPriorityCalc → 决定先后手
4. 按先后手顺序依次执行行动：
   a. 如果是招式：
      - dispatch OnBeforeMove
      - loop 1~N hits:
        * dispatch OnAccuracyCalc → OnTryHit → OnDamageCalc → OnAfterDamage
        * dispatch OnMoveEffect
      - dispatch OnAfterMove
   b. 如果是换人：
      - dispatch OnSwitchOut
      - dispatch OnSwitchIn
5. dispatch OnResidual (剩饭、灼伤、沙暴...)
6. dispatch OnTurnEnd
```
