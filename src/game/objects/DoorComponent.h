#pragma once

#include <string>
#include <glm/glm.hpp>
#include "engine/component/Component.h"
#include "engine/object/GameObject.h"
#include "engine/utils/Sequence.h"

class DoorComponent : public Component
{
    glm::vec2   toPos__;          // 目标场景中的坐标
    std::string toScene__;        // 目标场景名称
    GameObject *obj__ = nullptr;  // 当前正在进入门的玩家或NPC

public:
    DoorComponent(const glm::vec2 &_Dst, const std::string &_DstScene)
        : toPos__(_Dst)
        , toScene__(_DstScene)
    {}

    void init() override;
    void update(float _Dt) override;

private:
    void __onEnter(GameObject *_Obj);
    void __onExit(GameObject *_Obj);

    Sequence seq__;  // 进门的整个过程
};