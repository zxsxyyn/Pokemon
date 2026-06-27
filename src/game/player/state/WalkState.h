#pragma once

#include <memory>
#include <glm/vec2.hpp>
#include "State.h"
#include "glm/detail/type_vec.hpp"

class MoveComponent;
class TransformComponent;

class WalkState : public State
{
    static constexpr float SPEED = 1.0f / 600.0f;

    TransformComponent *trans__ = nullptr;
    glm::vec2           startPos__;
    glm::vec2           endPos__;
    float               progress__ = 0.0f;  // 0.0 - 1.0
    bool                moveAble__ = true;
    bool                trigger__  = false;  // 是否触发
    bool                force__    = false;  // 强制移动
    /**
     * @brief 检测是否可以移动到指定位置
     * @param _Pos 目标位置,单位:像素
     */
    bool __isTileWalkable(const glm::vec2 &_Pos) const;

    /**
     * @brief 检测是否可以触发指定位置
     * @param _Pos 目标位置,单位:像素
     */
    bool __isTileTrigger(const glm::vec2 &_Pos) const;

    void __playWalkAnimation();

    /**
     * @brief 插值函数
     * @param _Start 起始点
     * @param _End 结束点
     * @param _Progress 进度,范围:0.0 - 1.0
     * @return 插值结果
     */
    glm::vec2 __lerp(glm::vec2 const &_Start, glm::vec2 const &_End, float _Progress);

public:
    using State::State;

    std::string name() const override { return "Walk"; }

    void enter() override;
    void enterForce();  // 强制进入并忽略碰撞检测
    void exit() override;

    std::unique_ptr<State> handleInput() override;
    std::unique_ptr<State> update(float _Dt) override;
};