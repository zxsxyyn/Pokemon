#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>
#include <string>
#include <utility>

class Component;
class Context;

enum class Tag
{
    NONE,
    PLAYER,
    NPC,
    DOOR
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
    Tag                tag() const { return tag__; }
    void               setTag(Tag tag) { tag__ = tag; }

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

    void update(float dt);
    void handleInput();
    void cleanup();

    std::string desc() const;

private:
    std::string                                                     name__;
    Tag                                                             tag__        = Tag::NONE;
    bool                                                            needRemove__ = false;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> components__;
};