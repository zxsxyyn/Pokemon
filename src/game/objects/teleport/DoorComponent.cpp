#include "DoorComponent.h"

#include <spdlog/spdlog.h>
#include "TeleportComponent.h"
#include "engine/core/Context.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"
#include "engine/object/GameObject.h"
#include "engine/component/AnimationComponent.h"
#include "engine/component/CollisionComponent.h"
#include "game/player/PlayerComponent.h"
#include "game/player/state/State.h"
#include "engine/scene/TileMapLoader.h"

void DoorComponent::_onEnter(GameObject *_Obj)
{
    /*
     *  1关闭Input
     *  2播放开门动画
     *  3播放player进门动画
     *  4播放门关闭动画
     *  6切换场景
     */
    obj__   = _Obj;
    auto sc = g_ctx->getSceneManager().currentScene();
    sc->setEnableInput(false);
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);
    auto ac = owner_->getComponent<AnimationComponent>();  // 播放开门动画
    ac->playAnimation("open");

    seq__.clear();
    seq__.when([ac]() { return ac->isAnimationFinished(); })
        .then([this]() {
            auto player = obj__->getComponent<PlayerComponent>();
            player->walkFront();
        })
        .wait(0.1f)  // 下一帧再继续
        .when([this]() {
            auto player = obj__->getComponent<PlayerComponent>();
            return player->stepOver();
        })
        .then([this, ac]() {
            auto player = obj__->getComponent<PlayerComponent>();
            player->walkStop();
            player->setVisible(false);
            ac->playAnimation("close");
        })
        .when([ac]() { return ac->isAnimationFinished(); })
        .then([this]() { _teleport(true); });
    seq__.start();
}

void DoorComponent::_onExit(GameObject *_Obj)
{
    /*
     *  1.关闭Input和碰撞判定
     *  2.obj出门向前一步
     *  3.播放关门动画
     *  4.开启Input和碰撞判定
     */
    obj__    = _Obj;
    auto ac  = owner_->getComponent<AnimationComponent>();
    auto ani = ac->getAnimation("close");
    if (ani.has_value()) { ac->setAnimationFrame(ani.value().lastFrame()); }
    auto sc = g_ctx->getSceneManager().currentScene();
    sc->setEnableInput(false);
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);
    auto ppc = obj__->getComponent<PlayerComponent>();
    ppc->walkFront();
    spdlog::info("exit door step: {}", ppc->stepOver());

    seq__.clear();
    seq__
        .wait(0.1f)  // 下一帧再继续
        .when([this]() { return obj__->getComponent<PlayerComponent>()->stepOver(); })
        .then([this, ppc]() {
            ppc->walkStop();
            auto ac = owner_->getComponent<AnimationComponent>();
            ac->playAnimation("close");
        })
        .when([this]() {
            auto ac = owner_->getComponent<AnimationComponent>();
            return ac->isAnimationFinished();
        })
        .then([sc, cc]() {
            spdlog::info("door close");
            sc->setEnableInput(true);
            cc->setEnable(true);
        });
    seq__.start();
}

void DoorComponent::update(float _Dt)
{
    if (seq__.isRunning()) { return seq__.update(_Dt); }

    TeleportComponent::update(_Dt);
}