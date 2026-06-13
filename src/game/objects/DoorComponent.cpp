#include "DoorComponent.h"
#include "engine/core/Context.h"
#include "engine/render/Animation.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"
#include "engine/object/GameObject.h"
#include "engine/component/AnimationComponent.h"
#include "engine/component/PhysicalComponent.h"
#include "engine/component/CollisionComponent.h"
#include "game/player/PlayerComponent.h"
#include "game/player/state/State.h"

void DoorComponent::__onEnter(GameObject *_Obj)
{
    obj__ = _Obj;

    // 进门过程中，禁止玩家操作
    auto sc = g_ctx->getSceneManager().currentScene();
    sc->setEnableInput(false);

    // 关闭碰撞
    auto cc = owner_->getComponent<CollisionComponent>();
    cc->setEnable(false);

    state__ = State::Opening;
    auto ac = owner_->getComponent<AnimationComponent>();  // 播放开门动画
    ac->playAnimation("open");
}

void DoorComponent::update(float _Dt)
{
    switch (state__) {
    case State::Idle:
    {
        auto pc = owner_->getComponent<PhysicalComponent>();
        if (pc->hasCollision()) { __onEnter(pc->collidedObjects().front()); }
    } break;
    case State::Opening:
    {
        auto ac = owner_->getComponent<AnimationComponent>();
        if (ac->isAnimationFinished()) {
            state__     = State::Enter;
            auto player = obj__->getComponent<PlayerComponent>();
            player->walkFront();  // 向前走一步
        };
    } break;
    case State::Enter:
    {
        auto player = obj__->getComponent<PlayerComponent>();
        if (player->stepOver()) {
            player->walkStop();
            player->setVisible(false);
            state__ = State::Closing;
            auto ac = owner_->getComponent<AnimationComponent>();
            ac->playAnimation("close");
        }
    } break;
    case State::Closing:
    {
        auto ac = owner_->getComponent<AnimationComponent>();
        if (ac->isAnimationFinished()) {
            // todo
        }
    } break;
    default: break;
    }
}