#pragma once

#include <memory>
#include <vector>

class Scene;

class SceneManager
{
    enum class PendingAction
    {
        NONE,
        PUSH,
        POP,
        REPLACE,
    };

    std::vector<std::unique_ptr<Scene>> scenes__;
    PendingAction                       pendingAction__ = PendingAction::NONE;
    std::unique_ptr<Scene>              pendingScene__;

public:
    SceneManager();
    ~SceneManager();

    void requestPushScene(std::unique_ptr<Scene> _Scene);
    void requestReplaceScene(std::unique_ptr<Scene> _Scene);
    void requestPopScene();

    Scene *currentScene() { return scenes__.back().get(); };

    void handleInput();
    void update(float _Dt);
    void cleanup();

private:
    void processPendingAction();
};