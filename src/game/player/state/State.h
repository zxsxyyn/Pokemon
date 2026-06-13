#pragma once

#include <memory>
#include <string>

class PlayerComponent;

class State
{
protected:
    PlayerComponent *player__ = nullptr;

public:
    State(PlayerComponent *_P)
        : player__(_P)
    {}
    virtual ~State() = default;

    virtual std::string name() const = 0;
    virtual void        enter()      = 0;
    virtual void        exit()       = 0;

    virtual std::unique_ptr<State> handleInput()     = 0;
    virtual std::unique_ptr<State> update(float _Dt) = 0;

protected:
    void _playAnimation(std::string const &_Name);
    bool _isAnimationFinished();
};