#include "TeleportComponent.h"
#include "engine/core/Context.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"
#include "engine/scene/TileMapLoader.h"
#include "engine/component/TransformComponent.h"
#include "engine/component/TriggerComponent.h"
#include "engine/render/Camera.h"
#include "engine/core/TileOccupancyGrid.h"
#include "game/player/PlayerComponent.h"

void TeleportComponent::update(float _Dt)
{
    auto tg = owner_->getComponent<TriggerComponent>();  // 触发器
    if (!tg || !tg->isTriggered()) { return; }

    obj__ = tg->getTriggerObject();
    if (obj__ == nullptr) { return; }

    auto pc2 = obj__->getComponent<PlayerComponent>();
    if (pc2->direction() == dir__) { _goIn(obj__); }
    else {
        _goOut(obj__);
    }
}

void TeleportComponent::_teleport(bool _EnableInput)
{
    auto          newScene = std::make_unique<Scene>(toScene__);
    TileMapLoader loader;
    loader.loadMap(toScene__, *newScene);
    auto &sm     = g_ctx->getSceneManager();
    auto  player = sm.currentScene()->takeGameObject(obj__->name());
    auto  plc    = player->getComponent<PlayerComponent>();
    auto  tc     = player->getComponent<TransformComponent>();
    plc->setVisible(true);
    tc->setPosition(toPos__ * 32.0f);
    newScene->setEnableInput(_EnableInput);
    auto &grid = g_ctx->getTileOccupancyGrid();
    auto  t    = grid.at(tc->position());
    if (t != nullptr && t->isTrigger) {
        auto tg = t->object->getComponent<TriggerComponent>();
        if (!tg->isTriggered()) { tg->setTriggered(true, plc->getOwner()); }
    }
    newScene->addGameObject(std::move(player));
    sm.requestReplaceScene(std::move(newScene));
    g_ctx->getCamera().unsetLimitBounds();  // 解除限制
}
