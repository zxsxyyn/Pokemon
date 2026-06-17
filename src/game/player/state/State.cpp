#include "State.h"
#include "engine/component/AnimationComponent.h"
#include "../PlayerComponent.h"

void State::_playAnimation(std::string const &_Name)
{
    auto ani = player__->getOtherComponent<AnimationComponent>();
    if (ani) { ani->playAnimation(_Name); }
}

bool State::_isAnimationFinished()
{
    auto ani = player__->getOtherComponent<AnimationComponent>();
    return ani ? ani->isAnimationFinished() : true;
}
