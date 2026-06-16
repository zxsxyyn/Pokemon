#include "StairwayComponent.h"
#include "engine/component/CollisionComponent.h"
#include "engine/core/Context.h"
#include "engine/scene/SceneManager.h"
#include "engine/scene/Scene.h"
#include "engine/object/GameObject.h"
#include "game/player/PlayerComponent.h"
#include "spdlog/spdlog.h"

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
    obj__   = _Obj;
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);
    auto ppc = obj__->getComponent<PlayerComponent>();
    ppc->walkFront();

    seq__.clear();
    seq__.wait(0.1f).when([ppc]() { return ppc->stepOver(); }).then([ppc, this]() {
        ppc->walkStop();
        _teleport(false);
        ppc->turnBack();  // 从楼梯门出来时，需要转身
    });
    seq__.start();
}

void StairwayComponent::_goOut(GameObject *_Obj)
{
    /**
     * 关闭碰撞,向前走一步
     */
    obj__   = _Obj;
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);
    auto ppc = obj__->getComponent<PlayerComponent>();
    ppc->walkFront();
    spdlog::info("player step :{}", ppc->stepOver());
    seq__.clear();
    seq__.wait(300.f).when([ppc]() { return ppc->stepOver(); }).then([ppc, cc]() {
        ppc->walkStop();
        cc->setEnable(true);
        g_ctx->getSceneManager().currentScene()->setEnableInput(true);
    });
    seq__.start();
}