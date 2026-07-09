#pragma once

#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <string>
#include <utility>
#include <functional>
#include "engine/component/Component.h"

class Context;

enum class Tag : uint8_t
{
    NONE         = 0,   // 无
    PLAYER       = 1,   // 玩家
    NPC          = 2,   // NPC
    DOOR         = 4,   // 门
    STATIC       = 8,   // 静态物体
    TRIGGER      = 16,  // 触发器
    INTERACTABLE = 32,  // 可交互的物体
};

class GameObject final
{
public:
    GameObject(const std::string &object_name);
    ~GameObject();
    GameObject(GameObject &&) = delete;

    void               setNeedRemove(bool need_remove) { needRemove__ = need_remove; }
    bool               isNeedRemove() const { return needRemove__; }
    std::string const &name() const { return name__; }
    bool               hasTag(Tag _Tag) const { return tag__ & static_cast<uint8_t>(_Tag); }
    void               addTag(Tag _Tag) { tag__ |= static_cast<uint8_t>(_Tag); }

    template <typename T, typename... Args>
    T *addComponent(Args &&...args)
    {
        static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");
        auto type_index          = std::type_index(typeid(T));
        auto component           = std::make_unique<T>(std::forward<Args>(args)...);
        auto ret                 = component.get();
        components__[type_index] = std::move(component);
        ret->setOwner(this);
        ret->init();
        return ret;
    }

    template <typename T>
    T *getComponent()
    {
        auto it = components__.find(std::type_index(typeid(T)));
        return it == components__.end() ? nullptr : static_cast<T *>(it->second.get());
    }

    template <typename T>
    bool hasCompoent()
    {
        return components__.count(std::type_index(typeid(T)));
    }

    template <typename T>
    void removeComponent()
    {
        auto it = components__.find(std::type_index(typeid(T)));
        if (it != components__.end()) components__.erase(it);
    }

    /*
     * 提供一个通用的访问器，用于访问所有类型为T的组件，并且保证组件非空
     */
    template <typename T>
    void visit(std::function<void(T *)> func)
    {
        auto it = components__.find(std::type_index(typeid(T)));
        if (it != components__.end() && it->second) func(static_cast<T *>(it->second.get()));
    }

    void update(float dt);
    void handleInput();
    void cleanup();

    std::string desc() const;

private:
    std::string                                         name__;
    uint8_t                                             tag__        = static_cast<uint8_t>(Tag::NONE);
    bool                                                needRemove__ = false;
    std::unordered_map<std::type_index, Component::Ptr> components__;
};