#pragma once

#include <memory>
#include "State.h"

class PlayerComponent;

class IdleState : public State
{
public:
    using State::State;
    void enter() override;
    void exit() override {}

    std::unique_ptr<State> handleInput() override;
    std::unique_ptr<State> update(float _Dt) override { return nullptr; }
};