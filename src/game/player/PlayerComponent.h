#pragma once

#include <memory>
#include <glm/vec2.hpp>
#include "engine/component/component.h"
#include "engine/object/GameObject.h"
#include "game/common/define.h"

class State;

class PlayerComponent : public Component
{
    bool                   moving      = false;
    Direction              direction__ = Direction::DOWN;
    std::unique_ptr<State> state__;
    GameObject            *trigger__ = nullptr;  // 待处理的触发器对象

public:
    PlayerComponent();
    ~PlayerComponent();

    void init() override;
    void handleInput() override;
    void update(float _Dt) override;

    void        setDirection(Direction _direction) { direction__ = _direction; }
    void        turnBack();
    Direction   direction() const { return direction__; }
    std::string state() const;  // 当前状态

    void setTrigger(GameObject *_trigger) { trigger__ = _trigger; }
    void checkTrigger();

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
    void __processTrigger();
};