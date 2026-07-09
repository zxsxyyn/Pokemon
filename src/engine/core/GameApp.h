#pragma once
#include <memory>
#include "TileOccupancyGrid.h"

struct SDL_Window;
struct SDL_Renderer;
class GameClock;
class ResourceManager;
class Renderer;
class RenderManager;
class Camera;
class Scene;
class Config;
class InputManager;
class SceneManager;
class DialogBox;
class InteractionEngine;

class GameApp
{
public:
    GameApp();
    ~GameApp();

    GameApp(GameApp &&) = delete;

    bool init();
    void run();
    void cleanup();

private:
    bool initSDL();
    bool initGameClock();
    bool initResourceManager();
    bool initRenderer();

    bool                               isRunning__   = true;
    SDL_Window                        *window__      = nullptr;
    SDL_Renderer                      *sdlRenderer__ = nullptr;
    std::unique_ptr<Config>            config__;
    std::unique_ptr<GameClock>         gameClock__;
    std::unique_ptr<InputManager>      inputManager__;
    std::unique_ptr<ResourceManager>   resourceManager__;
    std::unique_ptr<Renderer>          renderer__;
    std::unique_ptr<RenderManager>     renderManager__;
    std::unique_ptr<Camera>            camera__;
    std::unique_ptr<SceneManager>      sceneManager__;
    std::unique_ptr<TileOccupancyGrid> tileOccupancyGrid__;
    std::unique_ptr<DialogBox>         dialogBox__;
    std::unique_ptr<InteractionEngine> interactionEngine__;
};
