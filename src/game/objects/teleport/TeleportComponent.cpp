#include "TeleportComponent.h"
#include "engine/core/Context.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"
#include "engine/scene/TileMapLoader.h"
#include "engine/component/TransformComponent.h"
#include "engine/component/PhysicalComponent.h"
#include "engine/render/Camera.h"
#include "game/player/PlayerComponent.h"

void TeleportComponent::update(float _Dt)
{
    auto pc = owner_->getComponent<PhysicalComponent>();
    if (!pc->hasCollision()) { return; }

    obj__    = pc->collidedObjects().front();
    auto pc2 = obj__->getComponent<PlayerComponent>();
    if (pc2->direction() == dir__) { _onEnter(obj__); }
    else {
        _onExit(obj__);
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
    newScene->addGameObject(std::move(player));
    newScene->setEnableInput(_EnableInput);
    sm.requestReplaceScene(std::move(newScene));
    g_ctx->getCamera().unsetLimitBounds();  // 解除限制
}
