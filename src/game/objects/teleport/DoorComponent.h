#pragma once

#include "engine/utils/Sequence.h"
#include "TeleportComponent.h"

class DoorComponent : public TeleportComponent
{
    glm::vec2   toPos__;          // 目标场景中的坐标
    std::string toScene__;        // 目标场景名称
    GameObject *obj__ = nullptr;  // 当前正在进入门的玩家或NPC

public:
    using TeleportComponent::TeleportComponent;

    void update(float _Dt) override;

private:
    void _onEnter(GameObject *_Obj) override;
    void _onExit(GameObject *_Obj) override;

    Sequence seq__;  // 进门/出门的整个过程
};