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
    virtual void        enter() {}
    virtual void        exit() {}

    virtual std::unique_ptr<State> handleInput() { return nullptr; }
    virtual std::unique_ptr<State> update(float) { return nullptr; }

protected:
    void _playAnimation(std::string const &_Name);
    bool _isAnimationFinished();
};