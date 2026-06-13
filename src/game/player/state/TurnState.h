#pragma once

#include "State.h"
#include "game/player/PlayerComponent.h"

class TurnState : public State
{
    Direction targetDir__;

public:
    TurnState(PlayerComponent *_Player, Direction _Dir)
        : State(_Player)
        , targetDir__(_Dir)
    {}

    std::string name() const override { return "Turn"; }

    void enter() override;
    void exit() override {}

    std::unique_ptr<State> handleInput() override { return nullptr; }
    std::unique_ptr<State> update(float _Dt) override;
};