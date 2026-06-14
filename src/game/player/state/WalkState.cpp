#include "WalkState.h"

#include <spdlog/spdlog.h>
#include "engine/component/PhysicalComponent.h"
#include "engine/core/Context.h"
#include "engine/core/InputManager.h"
#include "engine/render/Camera.h"
#include "engine/component/TransformComponent.h"

#include "game/player/component/MoveComponent.h"
#include "../PlayerComponent.h"
#include "IdleState.h"
#include "TurnState.h"

void WalkState::enter()
{
    moveComponent__ = player__->getOtherComponent<PhysicalComponent>();
    // moveComponent__->setStepOver(false);
    switch (player__->direction()) {
    case Direction::LEFT:
        _playAnimation("walk_left" + std::to_string(footstepIndex__));
        player__->setVelocity({ -speed__, 0.f });
        break;
    case Direction::RIGHT:
        _playAnimation("walk_right" + std::to_string(footstepIndex__));
        player__->setVelocity({ speed__, 0.f });
        break;
    case Direction::UP:
        _playAnimation("walk_up" + std::to_string(footstepIndex__));
        player__->setVelocity({ 0.f, -speed__ });
        break;
    case Direction::DOWN:
        _playAnimation("walk_down" + std::to_string(footstepIndex__));
        player__->setVelocity({ 0.f, speed__ });
        break;
    default: break;
    }
    footstepIndex__ = (footstepIndex__ + 1) % 2;
}

void WalkState::exit() {}

std::unique_ptr<State> WalkState::handleInput()
{
    if (!moveComponent__->stepOver()) return nullptr;
    auto trans = player__->getOtherComponent<TransformComponent>();
    // spdlog::info(g_ctx->getCamera().desc());
    moveComponent__->setVelocity({ 0.f, 0.f });

    Direction direction = player__->direction();
    auto     &input     = g_ctx->getInput();

    if (input.isActionDown("left")) {
        if (direction != Direction::LEFT) { return std::make_unique<TurnState>(player__, Direction::LEFT); }
        else {
            moveComponent__->setVelocity({ -speed__, 0.f });
            _playAnimation("walk_left" + std::to_string(footstepIndex__));
        }
    }
    else if (input.isActionDown("right")) {
        if (direction != Direction::RIGHT) { return std::make_unique<TurnState>(player__, Direction::RIGHT); }
        else {
            moveComponent__->setVelocity({ speed__, 0.f });
            _playAnimation("walk_right" + std::to_string(footstepIndex__));
        }
    }
    else if (input.isActionDown("up")) {
        if (direction != Direction::UP) { return std::make_unique<TurnState>(player__, Direction::UP); }
        else {
            moveComponent__->setVelocity({ 0.f, -speed__ });
            _playAnimation("walk_up" + std::to_string(footstepIndex__));
        }
    }
    else if (input.isActionDown("down")) {
        if (direction != Direction::DOWN) { return std::make_unique<TurnState>(player__, Direction::DOWN); }
        else {
            moveComponent__->setVelocity({ 0.f, speed__ });
            _playAnimation("walk_down" + std::to_string(footstepIndex__));
        }
    }
    else {
        return std::make_unique<IdleState>(player__);
    }
    footstepIndex__ = (footstepIndex__ + 1) % 2;
    return nullptr;
}

std::unique_ptr<State> WalkState::update(float _Dt)
{
    // processInput__ = moveComponent__->stepOver();
    return nullptr;
}
