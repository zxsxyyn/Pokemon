#pragma once

#include <memory>
#include <glm/vec2.hpp>
#include "State.h"

class MoveComponent;
class TransformComponent;

class WalkState : public State
{
    static constexpr float SPEED = 32.0f / 600.0f;

    TransformComponent *trans__ = nullptr;
    glm::vec2           startPos__;
    glm::vec2           endPos__;
    float               progress__ = 0.0f;  // 0.0 - 1.0

    /**
     * @brief 检测是否可以移动到指定位置
     * @param _Pos 目标位置,单位:像素
     */
    bool isTileWalkable(const glm::vec2 &_Pos) const;

    /**
     * @brief 检测是否可以触发指定位置
     * @param _Pos 目标位置,单位:像素
     */
    bool isTileTrigger(const glm::vec2 &_Pos) const;

    void playWalkAnimation();

    void lerp();

public:
    using State::State;

    std::string name() const override { return "Walk"; }

    void enter() override;
    void exit() override;

    std::unique_ptr<State> handleInput() override;
    std::unique_ptr<State> update(float _Dt) override;
};