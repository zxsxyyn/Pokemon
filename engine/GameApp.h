#pragma once
#include <memory>

struct SDL_Window;
struct SDL_Renderer;
class GameClock;

class GameApp {
public:
    GameApp();
    ~GameApp();

    /*
    *   禁止拷贝 移动
    */
    GameApp(GameApp&& other) = delete;

    bool init();
    void run();
    void cleanup();

private:
    bool m_is_running = true;
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    std::unique_ptr<GameClock> m_game_clock;
};
