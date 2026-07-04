#include "IdleState.h"

#include "engine/core/Context.h"
#include "engine/core/InputManager.h"
#include "engine/core/DialogBox.h"

#include "TurnState.h"
#include "WalkState.h"
#include "InteractState.h"
#include "engine/object/GameObject.h"

void IdleState::enter() {}

std::unique_ptr<State> IdleState::handleInput()
{
    auto &input = g_ctx->getInput();
    auto  dir   = player__->direction();

    if (input.isActionDown("left")) {
        if (dir != Direction::LEFT) { return std::make_unique<TurnState>(player__, Direction::LEFT); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("right")) {
        if (dir != Direction::RIGHT) { return std::make_unique<TurnState>(player__, Direction::RIGHT); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("up")) {
        if (dir != Direction::UP) { return std::make_unique<TurnState>(player__, Direction::UP); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("down")) {
        if (dir != Direction::DOWN) { return std::make_unique<TurnState>(player__, Direction::DOWN); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionPressed("J")) {
        // todo: check front is interactable, if so, enter InteractState
        return std::make_unique<InteractState>(player__);
    }
    return nullptr;
}