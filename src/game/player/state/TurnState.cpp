#include "TurnState.h"
#include "IdleState.h"

void TurnState::enter()
{
    player__->setDirection(targetDir__);
    switch (targetDir__) {
    case Direction::UP: _playAnimation("turn_up"); break;
    case Direction::DOWN: _playAnimation("turn_down"); break;
    case Direction::LEFT: _playAnimation("turn_left"); break;
    case Direction::RIGHT: _playAnimation("turn_right"); break;
    default: break;
    }
}

std::unique_ptr<State> TurnState::update(float _Dt)
{
    return _isAnimationFinished() ? std::make_unique<IdleState>(player__) : nullptr;
}