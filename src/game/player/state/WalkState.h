#pragma once

#include <memory>
#include "State.h"

class MoveComponent;

class WalkState : public State
{
    MoveComponent *moveComponent__ = nullptr;
    const float    speed__         = 32.0f / 800.0f;
    bool           processInput__  = true;
    int            footstepIndex__ = 0;  // 0 为左脚，1为右脚

public:
    using State::State;

    void enter() override;
    void exit() override;

    std::unique_ptr<State> handleInput() override;
    std::unique_ptr<State> update(float _Dt) override;
};