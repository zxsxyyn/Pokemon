#include "WalkState.h"

#include <memory>
#include <spdlog/spdlog.h>
#include "magic_enum/magic_enum.hpp"
#include "engine/component/AnimationComponent.h"
#include "engine/component/TriggerComponent.h"
#include "engine/object/GameObject.h"
#include "engine/core/Context.h"
#include "engine/component/TransformComponent.h"
#include "engine/core/TileOccupancyGrid.h"
#include "game/common/define.h"

#include "../PlayerComponent.h"
#include "IdleState.h"
#include "engine/utils/StringUtils.h"

void WalkState::enter()
{
    trans__    = player__->getOwner()->getComponent<TransformComponent>();
    startPos__ = trans__->position();
    endPos__   = startPos__ + directionToVec2(player__->direction()) * TILE_SIZE;
    progress__ = 0.0f;
    if (!force__) {
        moveAble__ = __isTileWalkable(endPos__);
        trigger__  = __isTileTrigger(endPos__);
        if (moveAble__) {  // 如果可以移动，则先在grid中预留位置
            auto &grid = g_ctx->getTileOccupancyGrid();
            grid.reserveTile(player__->getOwner(), endPos__);
        }
    }
    __playWalkAnimation();
}

void WalkState::enterForce()
{
    force__ = true;
    enter();
}

void WalkState::exit() {}

// 输入处理, 移动中不能处理输入
std::unique_ptr<State> WalkState::handleInput() { return nullptr; }

std::unique_ptr<State> WalkState::update(float _Dt)
{
    if (trigger__) {
        auto &grid = g_ctx->getTileOccupancyGrid();
        auto  t    = grid.at(endPos__);
        auto  tg   = t->object->getComponent<TriggerComponent>();
        tg->setTriggered(true, player__->getOwner());
        return std::make_unique<IdleState>(player__);
    }
    // 即便不能移动，也要等待动画播放完毕
    progress__ += SPEED * _Dt;
    if (progress__ >= 1.0f) {
        if (moveAble__) {  // 如果可以移动，则提交本次移动
            trans__->setPosition(endPos__);
            auto &grid = g_ctx->getTileOccupancyGrid();
            if (!force__) { grid.commitMove(player__->getOwner(), startPos__, endPos__); }
        }
        return std::make_unique<IdleState>(player__);
    };
    if (moveAble__) { trans__->setPosition(__lerp(startPos__, endPos__, progress__)); }
    return nullptr;
}

glm::vec2 WalkState::__lerp(glm::vec2 const &_A, glm::vec2 const &_B, float _T) { return _A + (_B - _A) * _T; }

bool WalkState::__isTileWalkable(glm::vec2 const &_Pos) const
{
    auto &grid = g_ctx->getTileOccupancyGrid();
    return !grid.isOccupied(_Pos);
}

void WalkState::__playWalkAnimation()
{
    auto dir     = magic_enum::enum_name<Direction>(player__->direction());
    auto aniName = "walk_" + StringUtils::toLower(std::string(dir)) + '1';
    player__->getOwner()->visit<AnimationComponent>(
        [&aniName](AnimationComponent *_Anim) { _Anim->playAnimation(aniName); });
}

bool WalkState::__isTileTrigger(glm::vec2 const &_Pos) const
{
    auto &grid = g_ctx->getTileOccupancyGrid();
    auto  t    = grid.at(_Pos);
    if (t && t->isTrigger && t->object) {
        auto tg = t->object->getComponent<TriggerComponent>();
        return !tg->isTriggered();  // 如果已经触发，则不能再次触发
    }
    return false;
}
