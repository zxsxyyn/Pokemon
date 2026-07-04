#pragma once

#include "State.h"

class InteractState : public State
{
public:
    using State::State;

    std::string name() const override { return "Interact"; }

    void enter() override;

    std::unique_ptr<State> update(float _Dt) override;
};
