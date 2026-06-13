#pragma once

#include <glm/vec2.hpp>
#include "Component.h"

class TransformComponent;

class PhysicalComponent : public Component
{
    friend class PhysicalEngine;

    glm::vec2   velocity__      = { 0.f, 0.f };
    float       totalDistance__ = 0.f;   // 距离上次stepOver的距离
    bool        stepOver__      = true;  // 是否位于瓦片单元格上
    const float step__          = 32.f;  // 瓦片单元格大小

public:
    PhysicalComponent() = default;

    void             setVelocity(glm::vec2 const &_V) { velocity__ = _V; }
    const glm::vec2 &velocity() { return velocity__; }

    void init() override;
    void update(float) override {}
    bool stepOver() const { return stepOver__; }
};