# 事件总线设计

## 一、事件枚举

对战中所有可能的"时刻"分三层：**回合流**、**招式流**、**状态流**，每一层都有对应的 before/after 钩子。

### 回合层

| 事件 | 说明 |
|------|------|
| `OnBattleStart` | 战斗开始（双方派出宝可梦后） |
| `OnTurnStart` | 回合开始 |
| `OnTurnEnd` | 回合结束 |
| `OnResidual` | 回合末残存效果（灼伤扣血、剩饭回复、天气伤害、灭歌计数……） |
| `OnPriorityCalc` | 先制度计算（用于决定先后手） |
| `OnBattleEnd` | 战斗结束 |

### 招式层

| 事件 | 说明 |
|------|------|
| `OnBeforeMoveSelect` | 玩家选招前 |
| `OnMoveSelected` | 选招完成 |
| `OnBeforeMove` | 出招前（麻痹、睡眠、冰冻、畏缩判定在这里） |
| `OnTryMove` | 尝试出招（封印、挑衅、守住拦截在这里） |
| `OnAccuracyCalc` | 命中率计算 |
| `OnTryHit` | 尝试命中（属性免疫、特性免疫拦截在这里） |
| `OnCriticalHitCalc` | 会心一击判定 |
| `OnDamageCalc` | 伤害计算管道（**核心**） |
| `OnAfterDamage` | 伤害结算后（树果触发、气势披带……） |
| `OnMoveEffect` | 招式附加效果结算（麻痹、畏缩、能力升降……） |
| `OnAfterMove` | 招式完全结算完毕 |

### 状态/能力/换人层

| 事件 | 说明 |
|------|------|
| `OnBeforeSwitch` | 换人前（踩影、沙穴拦截） |
| `OnSwitchOut` | 换下时（自然回复、再生力触发） |
| `OnSwitchIn` | 换上时（威吓、降雨、入场钉子……） |
| `OnAfterSwitch` | 换人完毕 |
| `OnStatChangeRequest` | 请求能力变化（恒净之躯拦截） |
| `OnStatChange` | 能力变化生效（好胜/不服输触发） |
| `OnStatusInflictRequest` | 请求赋予异常状态 |
| `OnStatusInflict` | 异常状态生效（毅力、同步触发） |
| `OnStatusCure` | 异常状态解除 |
| `OnItemUse` | 道具使用 |
| `OnItemRemove` | 道具被移除（拍落、戏法） |
| `OnFaint` | 濒死（引爆、自信过度触发） |
| `OnPPLoss` | PP消耗（压迫感） |

---

## 二、事件上下文（Per-event Context）

每个事件携带自己专用的上下文结构体，不使用大一统的 `EventContext`。

### 伤害计算上下文

```cpp
struct DamageCalcContext {
    Pokemon& source;
    Pokemon& target;
    const MoveData& move;
    int baseDamage;                 // 基础伤害（公式计算结果）
    int finalDamage;                // 最终伤害（每个监听器可以修改这个）
    double typeEffectiveness;       // 属性克制倍率
    bool isCritical;                // 是否会心
    bool sourceHasSTAB;
    bool cancelled;                 // 设为 true 完全取消
};
```

### 换人上下文

```cpp
struct SwitchInContext {
    Pokemon& pokemon;
    int slotIndex;                  // 双打时哪个位置
    bool isFirstSwitch;             // 开场换人 vs 战中换人
};
```

### 能力变化上下文

```cpp
struct StatChangeContext {
    Pokemon& target;
    Stat stat;                      // ATK / DEF / SPA / SPD / SPE
    int stages;                     // +1 / -2 等
    Pokemon* source;                // 谁造成的（可能为 null，如顺风）
    const MoveData* move;           // 哪个招式造成的（可能为 null）
    bool cancelled;                 // 设为 true 阻止变化
};
```

### 命中判定上下文

```cpp
struct TryHitContext {
    Pokemon& source;
    Pokemon& target;
    const MoveData& move;
    bool hitBlocked;                // 被拦截
    bool immune;                    // 免疫
    std::string blockedReason;      // 给玩家看的提示文字
};
```

---

## 三、监听器注册

每个"效果源"在合适的时机向 EventBus 注册监听器：

| 时机 | 效果源 | 注册的监听器 |
|------|--------|-------------|
| 宝可梦上场 | 特性 | `OnSwitchIn`（威吓）、`OnDamageCalc`（硬壳盔甲）、`OnStatChangeRequest`（恒净之躯）…… |
| 宝可梦上场 | 持有道具 | `OnResidual`（剩饭）、`OnDamageCalc`（达人带）…… |
| 宝可梦被赋予状态 | 状态 | `OnResidual`（灼伤扣血）、`OnDamageCalc`（灼伤物攻减半）、`OnBeforeMove`（麻痹/睡眠跳过行动）…… |
| 招式使用时 | 招式 | `OnDamageCalc`（计算伤害）、`OnMoveEffect`（附加效果）…… |
| 天气/场地设置时 | 天气/场地 | `OnDamageCalc`（雨天水系×1.5）、`OnResidual`（沙暴扣血）…… |
| 招式附加效果 | 光墙/反射壁等 | `OnDamageCalc`（减半）…… |

**注销时机**：宝可梦离场（濒死/换下）、状态解除、道具消耗、天气结束等。

---

## 四、监听器结构

```cpp
struct EventListener {
    ListenerId id;              // 唯一ID，用于注销
    int priority;               // 同一个 event 内的执行顺序（数值越小越先）
    ListenerSource sourceType;  // Ability / Item / Status / Move / Weather / Field
    Pokemon* owner;             // 这个效果属于谁（用于 Mold Breaker 跳过判定）

    // 回调函数（每个事件类型签名不同）
    // 返回 bool：true = 让管道继续，false = 停止传播
    using DamageCalcCallback = std::function<bool(DamageCalcContext&)>;
    using SwitchInCallback   = std::function<bool(SwitchInContext&)>;
    // ...
};
```

**priority 的设计**：不是全局统一值，而是每个事件类型内部独立排序。这样不同事件的优先级策略不同——伤害计算管道需要的层数比"换人时触发特性"多得多。

伤害计算的典型 priority 分配：

| priority | 内容 |
|----------|------|
| -1 | 先发拦截（替身、守住完全挡下，设 `cancelled = true`） |
| 0 | 伤害公式计算（设置 `baseDamage`） |
| 100 | STAB 修正、属性克制修正 |
| 200 | 天气修正（雨天、晴天） |
| 300 | 状态修正（灼伤物攻 ×0.5） |
| 400 | 特性修正（硬壳盔甲、毛皮大衣、神奇鳞片……） |
| 500 | 道具修正（达人带、生命宝珠……） |
| 600 | 场地修正（光墙、反射壁） |
| 700 | 随机数（×0.85 ~ 1.0） |
| MAX | 最终 clamp（不能低于 1，气势披带锁 1HP） |

---

## 五、核心 API

```cpp
class EventBus {
public:
    // 订阅：返回 ListenerId 用于后续注销
    template<BattleEvent E>
    ListenerId subscribe(int priority,
                         ListenerSource sourceType,
                         Pokemon* owner,
                         CallbackFor<E> callback);

    // 注销
    void unsubscribe(ListenerId id);

    // 按 owner 批量注销（宝可梦离场时）
    void unsubscribeByOwner(Pokemon* owner);

    // 派发事件：按优先级依次调用所有监听器
    // 返回最终的 context，让调用方检查结果
    template<BattleEvent E>
    ContextFor<E>& dispatch(ContextFor<E>& ctx,
                            Filter filter = {});

    // 调试：打印所有注册的监听器
    void debugDump() const;
};
```

---

## 六、Mold Breaker（破格）的处理

破格类特性（破格、涡轮火焰、兆级电压）需要**跳过对方特性监听器**。

方案：`dispatch()` 接受一个可选的 **Filter** 参数：

```cpp
struct Filter {
    bool skipAbilities = false;      // 跳过特性监听器
    Pokemon* skipOwner = nullptr;    // 跳过特定宝可梦的监听器
    ListenerSource skipSource = {};  // 跳过特定类型的监听器
};
```

破格在 `OnDamageCalc` 时：

```cpp
// 持有破格的宝可梦出招时
Filter moldBreakerFilter;
moldBreakerFilter.skipAbilities = true;
moldBreakerFilter.skipOwner = &targetPokemon; // 只跳过目标方的特性
bus.dispatch<BattleEvent::OnDamageCalc>(ctx, moldBreakerFilter);
```

---

## 七、管道执行流程

```cpp
template<BattleEvent E>
ContextFor<E>& EventBus::dispatch(ContextFor<E>& ctx, Filter filter) {
    auto& listeners = listeners_[static_cast<int>(E)]; // 按 event 索引
    std::sort(listeners.begin(), listeners.end(),
              [](auto& a, auto& b) { return a.priority < b.priority; });

    for (auto& listener : listeners) {
        // Filter 检查
        if (filter.skipAbilities && listener.sourceType == ListenerSource::Ability) continue;
        if (filter.skipOwner == listener.owner) continue;

        bool shouldContinue = listener.callback(ctx);

        if (!shouldContinue || ctx.cancelled) break; // 停止传播
    }
    return ctx;
}
```

---

## 八、实战示例：十万伏特完整流程

假设皮卡丘（避雷针，生命宝珠）对暴鲤龙（飞行+水，威吓）使用十万伏特：

```
1. OnBeforeMove       → 皮卡丘未被麻痹/睡眠 → 通过
2. OnTryMove          → 无挑衅/封印/守住拦截 → 通过
3. OnAccuracyCalc     → 十万伏特命中100 → 通过
4. OnTryHit           → 飞行+水不被电系免疫 → 通过
                       → 避雷针？不对，避雷针在目标身上才触发，这里目标是暴鲤龙 → 不触发
5. OnCriticalHitCalc  → 无聚焦镜/超幸运 → 不会心
6. OnDamageCalc:
   priority   0: 基础伤害 = 90 * ... = 120
   priority 100: 电打水+飞，暴鲤龙0.25倍？不，水弱电(×2)飞抗电(×0.5) = ×1 → typeEff=1.0
   priority 200: 无天气 → skip
   priority 300: 无灼伤 → skip
   priority 400: 无相关特性 → skip
   priority 500: 生命宝珠 ×1.3 → finalDamage = 156
   priority 600: 无墙 → skip
   priority 700: 随机数 0.93 → finalDamage = 145
   priority MAX: clamp → 145 (大于1，不触发气腰)
7. OnAfterDamage      → 暴鲤龙 HP -= 145
8. OnMoveEffect       → 十万伏特10%麻痹判定 → 未触发
9. OnAfterMove        → 皮卡丘生命宝珠自身扣血
10. OnFaint           → 暴鲤龙是否濒死？未濒死，跳过
```

---

## 九、设计取舍与边界问题

### 事件粒度要多细？

不能太粗（`OnMove` 一个大事件包办一切），也不能太细（`OnDamageCalcSubStep3` 这种没必要）。原则：**每个"可被特性/道具/状态独立拦截或修改的时机"就成为一个事件。**

### 监听器能否动态注册新监听器？

可以。比如 `OnDamageCalc` 中某特性触发，在 `OnAfterDamage` 中注册一个临时监听器（一次性效果）。只要 dispatch 内部正确排序，新注册的会在下次同事件派发时生效。

### 是否需要"拦截链"和"修改链"分离？

不需要。`cancelled` 标志位足以区分拦截，返回 `false` 停止传播就是一种强拦截。比分离两条链简单得多。

### 双打/三打怎么处理？

事件上下文中的 `source` / `target` 是单个宝可梦指针。AOE 招式时，对每个目标分别触发事件链。位置相关效果（如顺风：全体队友）由监听器自己遍历场上宝可梦。
