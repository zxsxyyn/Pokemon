#pragma once

#include "engine/component/Component.h"
#include <glm/vec2.hpp>

class TransformComponent;

class MoveComponent : public Component
{
    TransformComponent *transform__    = nullptr;
    glm::vec2           velocity__     = { 0.f, 0.f };
    bool                stepOver__     = true;   // 用于判断是否已经完成一整格的移动
    float               displacement__ = 0.f;    // 当前的位移量
    float               step__         = 32.0f;  // 步长，即一格的长度 默认为32

public:
    MoveComponent() = default;

    void             setVelocity(glm::vec2 _V) { velocity__ = _V; }
    const glm::vec2 &velocity() const { return velocity__; }
    bool             stepOver() const { return stepOver__; }

    void init() override;
    void update(float _Dt) override;
};