#pragma once

#include <glm/vec2.hpp>
#include "Component.h"

class TransformComponent;

class PhysicalComponent : public Component
{
    glm::vec2           velocity__ = { 0.f, 0.f };
    TransformComponent *trans__;
    bool                stepOver__ = false;

public:
    PhysicalComponent() = default;

    void setVelocity(glm::vec2 const &_V) { velocity__ = _V; }

    void init() override;
    void update(float _Dt) override;
    bool stepOver() const { return stepOver__; }
};