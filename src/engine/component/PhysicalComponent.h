#pragma once

#include <glm/vec2.hpp>
#include <vector>
#include "Component.h"

class TransformComponent;

class PhysicalComponent : public Component
{
    friend class PhysicalEngine;

    glm::vec2                 velocity__      = { 0.f, 0.f };
    float                     totalDistance__ = 0.f;   // 距离上次stepOver的距离
    bool                      stepOver__      = true;  // 是否位于瓦片单元格上
    const float               step__          = 32.f;  // 瓦片单元格大小
    bool                      hasCollision__  = false;
    bool                      isStatic__      = false;
    std::vector<GameObject *> collidedObjects__;

public:
    PhysicalComponent() = default;

    void                       setVelocity(glm::vec2 const &_V) { velocity__ = _V; }
    const glm::vec2           &velocity() { return velocity__; }
    bool                       isStatic() const { return isStatic__; }
    bool                       hasCollision() const { return hasCollision__; }
    void                       setCollision(bool _collision) { hasCollision__ = _collision; }
    void                       addCollision(GameObject *_obj) { collidedObjects__.push_back(_obj); }
    void                       clearCollisions() { collidedObjects__.clear(); }
    std::vector<GameObject *> &collidedObjects() { return collidedObjects__; }

    void init() override;
    void update(float) override {}
    void cleanup() override;
    bool stepOver() const;  // 是否位于瓦片单元格上
    void setStepOver(bool _stepOver) { stepOver__ = _stepOver; }
};