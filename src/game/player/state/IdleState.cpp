#include "IdleState.h"

#include "engine/component/InteractableComponent.h"
#include "engine/core/Context.h"
#include "engine/core/InputManager.h"

#include "TurnState.h"
#include "WalkState.h"
#include "InteractState.h"
#include "engine/object/GameObject.h"
#include "engine/component/TransformComponent.h"
#include "engine/core/TileOccupancyGrid.h"
#include "game/common/define.h"

void IdleState::enter() {}

std::unique_ptr<State> IdleState::handleInput()
{
    auto &input = g_ctx->getInput();
    auto  dir   = player__->direction();

    if (input.isActionDown("left")) {
        if (dir != Direction::LEFT) { return std::make_unique<TurnState>(player__, Direction::LEFT); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("right")) {
        if (dir != Direction::RIGHT) { return std::make_unique<TurnState>(player__, Direction::RIGHT); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("up")) {
        if (dir != Direction::UP) { return std::make_unique<TurnState>(player__, Direction::UP); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionDown("down")) {
        if (dir != Direction::DOWN) { return std::make_unique<TurnState>(player__, Direction::DOWN); }
        else {
            return std::make_unique<WalkState>(player__);
        }
    }
    else if (input.isActionPressed("J")) {
        auto trans = player__->getOwner()->getComponent<TransformComponent>();
        auto front = trans->position() + directionToVec2(player__->direction()) * TILE_SIZE;
        auto t     = g_ctx->getTileOccupancyGrid().at(front);
        if (t && t->object && t->object->hasTag(Tag::INTERACTABLE)) {
            return std::make_unique<InteractState>(player__, t->object->getComponent<InteractableComponent>());
        }
    }
    return nullptr;
}