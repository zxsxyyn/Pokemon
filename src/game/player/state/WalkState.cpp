#include "WalkState.h"

#include <spdlog/spdlog.h>
#include "engine/core/Context.h"
#include "engine/core/InputManager.h"
#include "engine/component/TransformComponent.h"
#include "game/common/TileOccupancyGrid.h"
#include "game/common/define.h"

#include "../PlayerComponent.h"
#include "IdleState.h"
#include "TurnState.h"

void WalkState::enter()
{
    startPos__ = trans__->position();
    endPos__   = startPos__ + directionToVec2(player__->direction()) * TILE_SIZE;
    if (!isTileWalkable(endPos__)) {
        // todo
        return;
    }
    progress__ = 0.0f;
    playWalkAnimation();
}

void WalkState::exit() {}

std::unique_ptr<State> WalkState::handleInput() { return nullptr; }

std::unique_ptr<State> WalkState::update(float _Dt) { return nullptr; }
