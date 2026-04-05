#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <spdlog/spdlog.h>
#include "GameClock.h"
#include "../resource/ResourceManager.h"
#include "GameApp.h"

GameApp::GameApp() = default;

GameApp::~GameApp()
{
    cleanup();
}

bool GameApp::init()
{
    if(!initSDL()) return false;
    if(!initResourceManager()) return false;
    if(!initGameClock()) return false;
    return true;
}

bool GameApp::initSDL()
{
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        spdlog::error("SDL_Init failed: {}", SDL_GetError());
        return false;
    }

    m_window = SDL_CreateWindow(
        "Pokemon Demo",
        800, 600,
        SDL_WINDOW_RESIZABLE);

    if (!m_window) {
        spdlog::error("SDL_CreateWindow failed: {}", SDL_GetError());
        return false;
    };

    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if(!m_renderer)
    {
        spdlog::error("SDL_CreateRenderer failed: {}", SDL_GetError());
        return false;
    }

    return true;
}

bool GameApp::initResourceManager()
{
    try{
        m_resource_manager = std::make_unique<ResourceManager>(m_renderer);
    }
    catch(const std::exception& e)
    {
        spdlog::error("Failed to initialize ResourceManager: {}", e.what());
        return false;
    }
    return true;
}

bool GameApp::initGameClock()
{
    m_game_clock = std::make_unique<GameClock>();
    m_game_clock->setTargetFPS(120);
    return true;
}

void GameApp::run()
{
    while(m_is_running)
    {
        SDL_Event event;
        SDL_PollEvent(&event);
        if(event.type == SDL_EVENT_QUIT)
        {
            m_is_running = false;
        }
        //todo:
        m_game_clock->update();
    }

    cleanup();
}

void GameApp::cleanup()
{
    m_is_running = false;
    m_resource_manager.reset();
    m_game_clock.reset();
    if(m_renderer)
    {
        SDL_DestroyRenderer(m_renderer);
        spdlog::debug("app clean renderer");
    }
    if(m_window)
    {
        SDL_DestroyWindow(m_window);
        spdlog::debug("app clean window");
    }
    SDL_Quit();
}