#pragma once

#include "Component.h"
#include <glm/vec2.hpp>

class TransformComponent : public Component
{
    glm::vec2 position__;

public:
    TransformComponent(glm::vec2 const &_Pos = { 0.0f, 0.0f })
        : position__(_Pos)
    {}

    const glm::vec2 &position() const { return position__; }
    void             setPosition(glm::vec2 const &_Pos) { position__ = _Pos; }

    void translate(glm::vec2 const &_Offset) { position__ += _Offset; }
    void update(float) override {}
};