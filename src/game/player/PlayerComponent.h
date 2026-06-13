#pragma once

#include <memory>
#include <glm/vec2.hpp>
#include "engine/component/component.h"
#include "engine/object/GameObject.h"

enum class Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class State;

class PlayerComponent : public Component
{
    bool                   moving      = false;
    Direction              direction__ = Direction::DOWN;
    std::unique_ptr<State> state__;

public:
    PlayerComponent();
    ~PlayerComponent();

    void init() override;
    void handleInput() override;
    void update(float _Dt) override;

    void      setDirection(Direction _direction) { direction__ = _direction; }
    Direction direction() const { return direction__; }
    void      setVelocity(glm::vec2 const &_V);
    bool      stepOver() const;

    // 前进一步
    void walkFront();
    void walkStop();

    void setVisible(bool _Flag);

    template <typename T>
    T *getOtherComponent()
    {
        return owner_->getComponent<T>();
    }

private:
    void __processCollision();
    void __enterDoor(GameObject *_door);
};