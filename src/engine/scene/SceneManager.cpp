#include "SceneManager.h"
#include <spdlog/spdlog.h>

#include "Scene.h"

SceneManager::SceneManager() = default;

SceneManager::~SceneManager() = default;

void SceneManager::requestPopScene()
{
    if (pendingAction__ != PendingAction::NONE) {
        spdlog::warn("SceneManager::requestPopScene: pendingAction__ is not NONE");
    }
    pendingAction__ = PendingAction::POP;
}

void SceneManager::requestPushScene(std::unique_ptr<Scene> _Scene)
{
    if (pendingAction__ != PendingAction::NONE) {
        spdlog::warn("SceneManager::requestPushScene: pendingAction__ is not NONE");
    }
    pendingAction__ = PendingAction::PUSH;
    pendingScene__  = std::move(_Scene);
}

void SceneManager::requestReplaceScene(std::unique_ptr<Scene> _Scene)
{
    if (pendingAction__ != PendingAction::NONE) {
        spdlog::warn("SceneManager::requestReplaceScene: pendingAction__ is not NONE");
    }
    pendingAction__ = PendingAction::REPLACE;
    pendingScene__  = std::move(_Scene);
}

void SceneManager::handleInput()
{
    if (scenes__.empty()) return;

    scenes__.back()->handleInput();
}

void SceneManager::update(float _Dt)
{
    if (!scenes__.empty()) { scenes__.back()->update(_Dt); }

    if (pendingAction__ != PendingAction::NONE) { processPendingAction(); }
}

void SceneManager::processPendingAction()
{
    switch (pendingAction__) {
    case PendingAction::PUSH: scenes__.push_back(std::move(pendingScene__)); break;
    case PendingAction::POP:
        scenes__.back()->cleanup();
        scenes__.pop_back();
        break;
    case PendingAction::REPLACE:
        scenes__.back()->cleanup();
        scenes__.pop_back();
        scenes__.push_back(std::move(pendingScene__));
        break;
    case PendingAction::NONE: break;
    default: break;
    }
    pendingAction__ = PendingAction::NONE;
}

void SceneManager::cleanup()
{
    while (!scenes__.empty()) {
        scenes__.back()->cleanup();
        scenes__.pop_back();
    }
}