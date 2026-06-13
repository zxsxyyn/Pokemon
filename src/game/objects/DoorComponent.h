#pragma once

#include <string>
#include <glm/glm.hpp>
#include "engine/component/Component.h"
#include "engine/object/GameObject.h"

class DoorComponent : public Component
{
    /**
     * @brief 门事件状态机
     */
    enum State
    {
        Idle,      // 空闲
        Opening,   // 开门中(正在播放开门动画)
        Enter,     // 进入中(玩家正在穿过门)
        Closing,   // 关门中(正在播放关门动画)
        Switching  // 切换场景中(正在切换场景)
    };

    glm::vec2   toPos__;                // 目标场景中的坐标
    std::string toScene__;              // 目标场景名称
    State       state__ = State::Idle;  // 当前状态
    GameObject *obj__   = nullptr;      // 当前正在进入门的玩家或NPC

public:
    DoorComponent(const glm::vec2 &_Dst, const std::string &_DstScene)
        : toPos__(_Dst)
        , toScene__(_DstScene)
    {}

    void update(float _Dt) override;

private:
    void __onEnter(GameObject *_Obj);
};