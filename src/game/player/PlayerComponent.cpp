#include "PlayerComponent.h"
#include <spdlog/spdlog.h>
#include "engine/component/SpriteComponent.h"
#include "engine/core/Context.h"
#include "engine/render/Camera.h"
#include "engine/object/GameObject.h"
#include "engine/component/PhysicalComponent.h"
#include "engine/component/CollisionComponent.h"
#include "engine/component/TransformComponent.h"
#include "game/objects/DoorComponent.h"
#include "state/IdleState.h"
#include "state/WalkState.h"

PlayerComponent::PlayerComponent() = default;

PlayerComponent::~PlayerComponent() = default;

void PlayerComponent::init()
{
    // owner_->addComponent<PhysicalComponent>();
    // owner_->addComponent<CollisionComponent>(glm::vec2{ 32.f, 32.f }, glm::vec2{ 0.f, 32.f }, false);
    auto trans = owner_->getComponent<TransformComponent>();
    state__    = std::make_unique<IdleState>(this);
    state__->enter();
    g_ctx->getCamera().setViewPort({ { 0.f, 0.f }, { 32.f * 15, 32.f * 10 } });
    g_ctx->getCamera().setFocus(&trans->position(), glm::vec2{ -32.f * 7, -32.f * 4 });
    g_ctx->getCamera().setLimitBounds({ { 0.f, 0.f }, { 32.f * 34, 32.f * 26 } });
    trans->translate(glm::vec2{ 0.1f, 0.1f });
}

void PlayerComponent::handleInput()
{
    auto next = state__->handleInput();
    if (next != nullptr) {
        state__->exit();
        state__ = std::move(next);
        state__->enter();
    }
}

void PlayerComponent::update(float _Dt)
{
    auto next = state__->update(_Dt);
    if (next != nullptr) {
        state__->exit();
        state__ = std::move(next);
        state__->enter();
    }
}

void PlayerComponent::setVelocity(glm::vec2 const &_V)
{
    auto mv = owner_->getComponent<PhysicalComponent>();
    mv->setVelocity(_V);
}

bool PlayerComponent::stepOver() const { return owner_->getComponent<PhysicalComponent>()->stepOver(); }

void PlayerComponent::__processCollision()
{
    auto pc = getOtherComponent<PhysicalComponent>();
    if (pc->hasCollision()) {
        for (auto &c : pc->collidedObjects()) {
            if (c->tag() == Tag::DOOR) { __enterDoor(c); }
        }
    }
}

void PlayerComponent::__enterDoor(GameObject *_Door) { auto tc = _Door->getComponent<DoorComponent>(); }

void PlayerComponent::walkFront()
{
    state__->exit();
    state__ = std::make_unique<WalkState>(this);
    state__->enter();
}

void PlayerComponent::walkStop()
{
    state__->exit();
    state__ = std::make_unique<IdleState>(this);
    state__->enter();
}

void PlayerComponent::setVisible(bool _Flag) { owner_->getComponent<SpriteComponent>()->setVisible(_Flag); }