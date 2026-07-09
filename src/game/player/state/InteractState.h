#pragma once

#include "State.h"

class InteractableComponent;

class InteractState : public State
{
    InteractableComponent *interactable__;

public:
    InteractState(PlayerComponent *_Player, InteractableComponent *_Interactable)
        : State(_Player)
        , interactable__(_Interactable)
    {}

    std::string name() const override { return "Interact"; }

    void enter() override;

    std::unique_ptr<State> update(float _Dt) override;
};
