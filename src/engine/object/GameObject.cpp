#include "GameObject.h"
#include <sstream>
#include <magic_enum/magic_enum.hpp>
#include "engine/component/component.h"

GameObject::GameObject(const std::string &object_name)
    : name__(object_name)
    , needRemove__(false)
{}

GameObject::~GameObject() { cleanup(); }

void GameObject::update(float dt)
{
    for (auto &[type, component] : components__) { component->update(dt); }
}

void GameObject::handleInput()
{
    for (auto &[type, component] : components__) { component->handleInput(); }
}

void GameObject::cleanup()
{
    for (auto &[type, component] : components__) { component->cleanup(); }
    components__.clear();
}

std::string GameObject::desc() const
{
    std::stringstream ss;
    ss << "GameObject: " << name__ << " with tag: " << magic_enum::enum_name<Tag>(tag__);
    return ss.str();
}