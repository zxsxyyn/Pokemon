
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
    /**
     * @brief 进门操作
     * @param _Obj 当前进入门的玩家或NPC
     */
    virtual void _goIn(GameObject *_Obj) = 0;

    /**
     * @brief 出门操作
     * @param _Obj 当前正在出门的玩家或NPC
     */
    virtual void _goOut(GameObject *_Obj) = 0;

    /**
     * @brief 传送至新的场景
     * @param _EnableInput 传送后是否允许输入(有过场动画时为false)
     */
    void _teleport(bool _EnableInput);

    GameObject *obj__ = nullptr;  // 当前正在进入门的玩家或NPC
};