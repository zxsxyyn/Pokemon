#include "PlayerComponent.h"
#include <spdlog/spdlog.h>
#include "engine/component/SpriteComponent.h"
#include "engine/component/TriggerComponent.h"
#include "engine/core/TileOccupancyGrid.h"
#include "engine/core/Context.h"
#include "engine/render/Camera.h"
#include "engine/object/GameObject.h"
#include "engine/component/TransformComponent.h"
#include "state/IdleState.h"
#include "state/WalkState.h"

PlayerComponent::PlayerComponent() = default;

PlayerComponent::~PlayerComponent() = default;

void PlayerComponent::init()
{
    auto trans = owner_->getComponent<TransformComponent>();
    state__    = std::make_unique<IdleState>(this);
    state__->enter();
    g_ctx->getCamera().setViewPort({ { 0.f, 0.f }, { 32.f * 15, 32.f * 10 } });
    g_ctx->getCamera().setFocus(&trans->position(), glm::vec2{ -32.f * 7, -32.f * 4 });
    g_ctx->getCamera().setLimitBounds({ { 0.f, 0.f }, { 32.f * 34, 32.f * 26 } });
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
    if (trigger__) { __processTrigger(); }
    auto next = state__->update(_Dt);
    if (next != nullptr) {
        state__->exit();
        state__ = std::move(next);
        state__->enter();
    }
}

void PlayerComponent::walkFront()
{
    state__->exit();
    auto newState = std::make_unique<WalkState>(this);
    newState->enterForce();
    state__ = std::move(newState);
}

void PlayerComponent::walkStop()
{
    state__->exit();
    state__ = std::make_unique<IdleState>(this);
    state__->enter();
}

void PlayerComponent::turnBack()
{
    switch (direction__) {
    case Direction::UP: direction__ = Direction::DOWN; break;
    case Direction::DOWN: direction__ = Direction::UP; break;
    case Direction::LEFT: direction__ = Direction::RIGHT; break;
    case Direction::RIGHT: direction__ = Direction::LEFT; break;
    default: break;
    }
}

void PlayerComponent::setVisible(bool _Flag) { owner_->getComponent<SpriteComponent>()->setVisible(_Flag); }

std::string PlayerComponent::state() const { return state__->name(); }

void PlayerComponent::checkTrigger()
{
    auto &grid = g_ctx->getTileOccupancyGrid();
    auto  t    = grid.at(owner_->getComponent<TransformComponent>()->position());
    if (t != nullptr && t->isTrigger) {
        auto tg = t->object->getComponent<TriggerComponent>();
        if (!tg->isTriggered()) { trigger__ = t->object; }
    }
}

void PlayerComponent::__processTrigger()
{
    // 激活对方的触发器, 触发任务由对方处理
    auto tg = trigger__->getComponent<TriggerComponent>();
    tg->setTriggered(true, owner_);
    trigger__ = nullptr;
}