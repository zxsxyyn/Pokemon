#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>
#include <string>
#include <utility>

class Component;
class Context;

class GameObject final
{
public:
    GameObject(const std::string &object_name);
    ~GameObject();
    GameObject(GameObject &&) = delete;

    void               setNeedRemove(bool need_remove) { m_need_remove = need_remove; }
    bool               isNeedRemove() const { return m_need_remove; }
    std::string const &getName() const { return m_name; }

    template <typename T, typename... Args>
    T *addComponent(Args &&...args)
    {
        static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");
        auto type_index          = std::type_index(typeid(T));
        auto component           = std::make_unique<T>(std::forward<Args>(args)...);
        auto ret                 = component.get();
        m_components[type_index] = std::move(component);
        ret->setOwner(this);
        ret->init();
        return ret;
    }

    template <typename T>
    T *getComponent()
    {
        auto it = m_components.find(std::type_index(typeid(T)));
        return it == m_components.end() ? nullptr : static_cast<T *>(it->second.get());
    }

    template <typename T>
    bool hasCompoent()
    {
        return m_components.count(std::type_index(typeid(T)));
    }

    template <typename T>
    void removeComponent()
    {
        auto it = m_components.find(std::type_index(typeid(T)));
        if (it != m_components.end()) m_components.erase(it);
    }

    void update(float dt);
    void handleInput();
    void cleanup();

private:
    std::string                                                     m_name;
    bool                                                            m_need_remove = false;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> m_components;
};