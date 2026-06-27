#include "StairwayComponent.h"
#include "engine/scene/Scene.h"
#include "engine/object/GameObject.h"
#include "game/player/PlayerComponent.h"
#include "engine/core/Context.h"
#include "engine/scene/SceneManager.h"
#include "engine/component/TriggerComponent.h"

void StairwayComponent::update(float _Dt)
{
    if (seq__.isRunning()) { return seq__.update(_Dt); }
    TeleportComponent::update(_Dt);
}

void StairwayComponent::_goIn(GameObject *_Obj)
{
    /**
     * 关闭碰撞,向前走一步
     * 场景切换
     */
    obj__    = _Obj;
    auto ppc = obj__->getComponent<PlayerComponent>();
    ppc->walkFront();

    seq__.clear();
    seq__.when([ppc]() { return ppc->state() == "Idle"; }).then([ppc, this]() {
        _teleport(false);
        ppc->turnBack();  // 从楼梯门出来时，需要转身 //todo 待优化
    });
    seq__.start();
}

void StairwayComponent::_goOut(GameObject *_Obj)
{
    /**
     * 关闭碰撞,向前走一步
     */
    obj__    = _Obj;
    auto ppc = obj__->getComponent<PlayerComponent>();
    ppc->walkFront();
    seq__.clear();
    seq__.when([ppc]() { return ppc->state() == "Idle"; }).then([ppc, this]() {
        g_ctx->getSceneManager().currentScene()->setEnableInput(true);
        auto tg = owner_->getComponent<TriggerComponent>();
        tg->setTriggered(false);  // 还原触发器状态
    });
    seq__.start();
}