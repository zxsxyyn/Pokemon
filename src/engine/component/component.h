#pragma once

#include <memory>
class Context;
class GameObject;

class Component
{
protected:
    GameObject *owner_ = nullptr;  // 组件所属的游戏对象

public:
    using Ptr            = std::unique_ptr<Component>;
    Component()          = default;
    virtual ~Component() = default;

    void        setOwner(GameObject *_Owner) { owner_ = _Owner; }
    GameObject *getOwner() { return owner_; }

    // 组件初始化
    virtual void init() {};

    // 处理输入事件
    virtual void handleInput() {};

    // 组件更新
    virtual void update(float) = 0;

    // 组件渲染
    virtual void render() {};

    // 清理资源
    virtual void cleanup() {};
};