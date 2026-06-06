#pragma once
#include <memory>

struct SDL_Window;
struct SDL_Renderer;
class GameClock;
class ResourceManager;
class Renderer;
class RenderManager;
class Camera;
class Scene;

class GameApp
{
public:
    GameApp();
    ~GameApp();

    GameApp(GameApp &&) = delete;

    bool init();
    void setCurrentScene(std::unique_ptr<Scene> _Scene);
    void run();
    void cleanup();

private:
    bool initSDL();
    bool initGameClock();
    bool initResourceManager();
    bool initRenderer();

    bool                             m_is_running   = true;
    SDL_Window                      *m_window       = nullptr;
    SDL_Renderer                    *m_sdl_renderer = nullptr;
    std::unique_ptr<GameClock>       m_game_clock;
    std::unique_ptr<ResourceManager> m_resource_manager;
    std::unique_ptr<Renderer>        m_renderer;
    std::unique_ptr<RenderManager>   m_render_mgr;
    std::unique_ptr<Camera>          m_camera;
    std::unique_ptr<Scene>           currentScene__;
};
