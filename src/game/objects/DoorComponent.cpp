#include "DoorComponent.h"
#include <memory>
#include "engine/core/Context.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"
#include "engine/object/GameObject.h"
#include "engine/component/AnimationComponent.h"
#include "engine/component/PhysicalComponent.h"
#include "engine/component/CollisionComponent.h"
#include "game/player/PlayerComponent.h"
#include "game/player/state/State.h"
#include "engine/scene/TileMapLoader.h"
#include "engine/component/TransformComponent.h"
#include "engine/render/Camera.h"

void DoorComponent::init()
{
    /*
     *  1关闭Input
     *  2播放开门动画
     *  3播放player进门动画
     *  4播放门关闭动画
     *  6切换场景
     */
    auto pc = owner_->getComponent<PhysicalComponent>();
    auto ac = owner_->getComponent<AnimationComponent>();
    seq__.when([pc]() { return pc->hasCollision(); })
        .then([this, pc]() { __onEnter(pc->collidedObjects().front()); })
        .when([ac]() { return ac->isAnimationFinished(); })
        .then([this]() {
            auto player = obj__->getComponent<PlayerComponent>();
            player->walkFront();
        })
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
        .then([this]() {
            auto          newScene = std::make_unique<Scene>(toScene__);
            TileMapLoader loader;
            loader.loadMap(toScene__, *newScene);
            auto &sm     = g_ctx->getSceneManager();
            auto  player = sm.currentScene()->takeGameObject(obj__->name());
            auto  plc    = player->getComponent<PlayerComponent>();
            auto  tc     = player->getComponent<TransformComponent>();
            plc->setVisible(true);
            tc->setPosition(toPos__ * 32.0f);
            newScene->addGameObject(std::move(player));
            sm.requestReplaceScene(std::move(newScene));
            g_ctx->getCamera().unsetLimitBounds();  // 解除限制
        });
    seq__.start();
}

void DoorComponent::__onEnter(GameObject *_Obj)
{
    obj__ = _Obj;

    // 进门过程中，禁止玩家操作
    auto sc = g_ctx->getSceneManager().currentScene();
    sc->setEnableInput(false);

    // 关闭碰撞
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);

    auto ac = owner_->getComponent<AnimationComponent>();  // 播放开门动画
    ac->playAnimation("open");
}

void DoorComponent::update(float _Dt)
{
    seq__.update(_Dt);
    return;
}