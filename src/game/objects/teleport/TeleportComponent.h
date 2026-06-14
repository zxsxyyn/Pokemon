
#pragma once

#include <string>
#include <glm/glm.hpp>
#include "engine/component/Component.h"
#include "engine/object/GameObject.h"
#include "game/common/define.h"

class TeleportComponent : public Component
{
    glm::vec2   toPos__;    // 目标场景中的坐标
    std::string toScene__;  // 目标场景名称
    Direction   dir__;      // 玩家进入门的方向

public:
    TeleportComponent(const glm::vec2 &_Dst, const std::string &_DstScene, Direction _Dir)
        : toPos__(_Dst)
        , toScene__(_DstScene)
        , dir__(_Dir)
    {}
    virtual ~TeleportComponent() override = default;
    virtual void update(float _Dt) override;

protected:
    virtual void _onEnter(GameObject *_Obj) = 0;
    virtual void _onExit(GameObject *_Obj)  = 0;
    void         _teleport(bool _EnableInput);

    GameObject *obj__ = nullptr;  // 当前正在进入门的玩家或NPC
};