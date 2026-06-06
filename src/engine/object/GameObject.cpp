#include "GameObject.h"
#include "engine/component/component.h"

GameObject::GameObject(const std::string &object_name)
    : m_name(object_name)
    , m_need_remove(false)
{}

GameObject::~GameObject() { cleanup(); }

void GameObject::update(float dt)
{
    for (auto &[type, component] : m_components) { component->update(dt); }
}

void GameObject::handleInput()
{
    for (auto &[type, component] : m_components) { component->handleInput(); }
}

void GameObject::cleanup()
{
    for (auto &[type, component] : m_components) { component->cleanup(); }
    m_components.clear();
}