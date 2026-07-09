# 招式实现思路

以三个不同复杂度级别的招式为例，说明在"事件总线 + 效果链"架构下的实现方式。

---

## 一、地震 — AOE + 特定状态增伤

**招式数据：** 地面系、物攻、威力 100、命中 100、全体邻近目标、可命中地下目标且伤害翻倍。

### 效果链

```
effects: [
    { type: DAMAGE }
]
```

只有一条 `DAMAGE` 效果，没有附加异常状态或能力变化。地震的"复杂性"不在效果链上，而在两件事：

1. **目标选择：全体邻近**
2. **对挖洞状态特判：CanHit+SemiInvulnerable ×2**

### 目标选择

`MoveData.target = ALL_ADJACENT`。执行招式时，引擎根据 target 类型遍历合法目标列表，**对每个目标独立触发完整的事件链**（OnTryHit → OnDamageCalc → OnAfterDamage → OnMoveEffect）。

```
for (auto& target : resolveTargets(move, ctx)) {
    ctx.setTarget(target);
    dispatch(OnTryHit, ctx);
    if (!ctx.hitBlocked) {
        dispatch(OnDamageCalc, ctx);   // 每个目标的属性克制独立计算
    }
}
```

双打时己方队友也会被地震击中——这是由 `ALL_ADJACENT` 的遍历逻辑决定的，招式本身不必声明。

### 挖洞 2× 伤害

在 MoveData 上增加一个半无敌状态命中表：

```json
{
    "canHitSemiInvulnerable": [
        { "state": "SEMI_INVULNERABLE_DIG", "multiplier": 2.0 }
    ]
}
```

`OnTryHit` 调度时，如果目标处于半无敌状态，引擎检查该表：

- 找不到匹配 → `hitBlocked = true`（招式落空 / 对一般招式就是"没打中"）
- 找到匹配 → 允许命中，**并且在后继 OnDamageCalc 的初始计算中将 `baseDamage *= multiplier`**

这样飞空（飞行系半无敌）不会被地震打中，而挖洞会被打中且伤害翻倍。

### 执行流程

```
先手方选择地震 → target = ALL_ADJACENT
  ├─ 对目标A（对方宝可梦，飞行系）
  │    OnTryHit → 飞行系不免疫地面 → 通过
  │    OnDamageCalc → 属性克制 ×1 → 随机数 → finalDamage = 93
  │    HP -= 93
  │
  ├─ 对目标B（对方正在挖洞，岩石系）
  │    OnTryHit → 半无敌状态检查 → 命中，multiplier ×2
  │    OnDamageCalc → baseDamage 已翻倍 → 属性克制 ×2 → finalDamage = 380
  │    HP -= 380 → 濒死!
  │
  └─ 对己方队友（双打时）
       OnTryHit → 通过
       OnDamageCalc → 属性克制 ×1 → 受到伤害
```

地震在效果链层面极其简单，所有的特殊行为都通过**目标选择器**和**半无敌状态表**这个通用机制处理。

---

## 二、飞膝踢 — 命中失败时反伤

**招式数据：** 格斗系、物攻、威力 130、命中 90、单体、Miss时自身受到最大HP一半的伤害。

### 效果链

```
effects: [
    { type: DAMAGE }
]
onMiss: [
    { type: RECOIL, ratio: 0.5, basedOnMaxHP: true }
]
```

核心机制是 **onMiss 效果链**：当招式未能命中目标时，不走主 effects，走 onMiss。

### Miss 的定义

以下情况都算 miss：

- 命中判定失败（90% accuracy roll 没通过）
- 目标使用守住 / 看穿
- 目标已不在场上（换人、濒死途中）
- 属性免疫（？）——**实际上免疫不算 miss**，只是伤害为 0。但飞膝踢在属性免疫时是否 crash？这里需要查游戏实际行为来决定 onMiss 的触发条件。

更具弹性的设计：`onMiss` 的触发条件可配置 —— `MISS_BY_ACCURACY | MISS_BY_PROTECT | MISS_BY_ABSENT`。对飞膝踢，三个都勾上。

### 执行流程

```
先手方选择飞膝踢
  ├─ dispatch(OnBeforeMove)
  │   → 麻痹判定 → 通过
  │
  ├─ 命中率计算：roll 1~100，结果 = 94 (大于 90)
  │   → MISS!
  │
  ├─ onMiss 效果链执行：
  │   RECOIL(ratio=0.5, basedOnMaxHP=true)
  │   → 自身 HP -= maxHP / 2
  │
  └─ （不触发伤残、不触发 OnAfterDamage、目标毫发无损）
```

命中成功时的流程：

```
  ├─ 命中率计算：结果 = 45 (小于等于 90) → HIT
  ├─ dispatch(OnDamageCalc) → 伤害 = 210
  ├─ 目标 HP -= 210
  ├─ （跳过 onMiss）
  └─ dispatch(OnAfterMove)
```

### 设计取舍

Q: 为什么 `onMiss` 是独立的列表而不是效果链中的一个 `condition = ON_MISS` 效果？

A: 两种方式都行，但独立列表更清晰 —— 命中和 Miss 是两个互斥分支，效果链不会"部分命中部分执行"。此外 onMiss 只在 DAMAGE 类招式上有意义，放在 MoveData 顶层而非嵌在 effects 中，语义更明确。

---

## 三、寄生种子 — 招式造成跨回合持久效果

**招式数据：** 草系、变化技、命中 90、单体、给对方附加寄生种子状态。

### 效果链

```
effects: [
    { type: VOLATILE_STATUS, status: LEECH_SEED }
]
```

招式本身极其简单，逻辑都在 **LEECH_SEED 这个易变状态的定义** 里。

### 易变状态：LEECH_SEED

易变状态与异常状态（灼伤/麻痹/睡眠等）的区别：**不会在交换后保留**，主要附着在场上宝可梦身上，随换人自动解除。

```cpp
VolatileStatus LEECH_SEED = {
    .id        = LEECH_SEED,
    .immunity  = [](Pokemon& target) {
        return !target.hasType(Type::GRASS); // 草系免疫
    },
    .onApply   = [](Pokemon& target, Pokemon* source) {
        target.volatileData["leechSeedSource"] = source;
    },
    .hooks     = {
        {
            .event = OnResidual,
            .priority = 500,
            .callback = [](EventContext& ctx) {
                auto* source = ctx.owner.volatileData["leechSeedSource"].as<Pokemon*>();
                int drain = ctx.owner.maxHP() / 8;
                ctx.owner.applyDamage(drain);
                source->heal(drain);
            }
        }
    },
    .onRemove  = [](Pokemon& target) {
        target.volatileData.erase("leechSeedSource");
    }
};
```

### 关键设计点

**1. source 的存储**

寄生种子需要记住"谁种的"（回复给谁）。在 `onApply` 回调中把 source 存到目标宝可梦的 volatile 数据域：

```cpp
target.volatileData["leechSeedSource"] = source;
```

`volatileData` 是一个 `std::unordered_map<std::string, std::any>` 或类似的泛型容器，给每个易变状态一个私有的键值空间。

**2. 监听器注册/注销**

给目标施加寄生种子时：

```
1. 免疫检查：目标是否草系？是 → stopped
2. onApply(target, source)  → 存储 source
3. bus.subscribe(OnResidual, 500, VolatileStatus, &target, hook.callback)
4. target.volatileStatuses.insert(LEECH_SEED)
```

目标换人时，`onLeaveField` 自动触发：

```
1. for (volatileId in target.volatileStatuses) {
       volatileData.onRemove(target);
       bus.unsubscribeBySource(VolatileStatus, &target);
   }
2. target.volatileStatuses.clear()
```

**3. 和异常状态的区别**

| | 异常状态（Burn/Sleep/...） | 易变状态（LeechSeed/Confusion/...） |
|---|---|---|
| 可否叠加 | 互斥（同一时刻只有一个） | 可同时存在多个 |
| 换人保留 | 是 | 否 |
| 数据结构 | 单个 StatusCondition 枚举 | `std::set<VolatileStatusId>` + volatileData map |

### 执行流程

```
先手方选择寄生种子 → target = 对方宝可梦

  ├─ 免疫检查：对方是否草系？
  │   是 → 招式失败，提示"对草系无效"
  │   否 → 继续
  │
  ├─ 命中率计算：roll 1~100，结果 = 55 → HIT
  │
  ├─ VOLATILE_STATUS 效果执行：
  │   ├─ onApply(target, source) → target 记住 source
  │   └─ bus.subscribe(OnResidual, callback)
  │
  └─ 回合结束 → dispatch(OnResidual)
      → 寄生种子 hook 触发：
        drain = target.maxHP / 8
        target.HP -= drain
        source.heal(drain)
        （此回调每回合自动执行直到换人或濒死）
```

### 寄生种子与多个 OnResidual 的交互

一个 OnResidual 事件上可能注册了 5+ 个监听器（灼伤、剧毒、剩饭、寄生种子、天气伤害……），它们按 priority 顺序执行。寄生种子的 priority 建议放在中间（500 左右），确保在其他扣血效果之后、回复效果之前执行，避免目标在扣血中途濒死导致寄生种子回复未触发的问题 —— 濒死检查只在所有 OnResidual 监听器执行完毕后统一判定。

---

## 总结：三个招式的复杂度层次

| 招式 | 复杂度来源 | 使用的机制 |
|------|-----------|-----------|
| 地震 | 目标选择 + 半无敌状态判定 | MoveData.target + `canHitSemiInvulnerable` 表 |
| 飞膝踢 | Miss时反伤 | MoveData.onMiss 效果链 |
| 寄生种子 | 跨回合持久效果 + source引用 | VOLATILE_STATUS 效果类型 + volatileData + EventBus 监听器 |

三层机制互不冲突，可以组合使用（比如一个招式同时有 AOE + onMiss + VOLATILE_STATUS）。大多数宝可梦招式都落在这三类覆盖范围内。
