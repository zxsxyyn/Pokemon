#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <memory>
#include <spdlog/spdlog.h>
#include <utility>
#include "GameClock.h"
#include "engine/resource/ResourceManager.h"
#include "engine/render/Camera.h"
#include "engine/render/Renderer.h"
#include "engine/render/RenderManager.h"
#include "engine/scene/Scene.h"
#include "GameApp.h"
#include "Context.h"

Context *g_ctx = nullptr;  // 定义全局上下文指针

GameApp::GameApp() = default;

GameApp::~GameApp()
{
    cleanup();
    spdlog::info("Game Normal Quit...");
}

void GameApp::setCurrentScene(std::unique_ptr<Scene> _Sc) { currentScene__ = std::move(_Sc); }

bool GameApp::init()
{
    if (!initSDL()) return false;
    if (!initResourceManager()) return false;
    if (!initGameClock()) return false;

    m_render_mgr = std::make_unique<RenderManager>();
    m_renderer   = std::make_unique<Renderer>(m_sdl_renderer, m_resource_manager.get());
    m_camera     = std::make_unique<Camera>();

    g_ctx = new Context(m_renderer.get(), m_render_mgr.get(), m_resource_manager.get(), m_camera.get());
    return true;
}

bool GameApp::initSDL()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        spdlog::error("SDL_Init failed: {}", SDL_GetError());
        return false;
    }

    m_window = SDL_CreateWindow("Pokemon Demo", 480, 336, SDL_WINDOW_RESIZABLE);

    if (!m_window) {
        spdlog::error("SDL_CreateWindow failed: {}", SDL_GetError());
        return false;
    };

    m_sdl_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_sdl_renderer) {
        spdlog::error("SDL_CreateRenderer failed: {}", SDL_GetError());
        return false;
    }

    return true;
}

bool GameApp::initResourceManager()
{
    try {
        m_resource_manager = std::make_unique<ResourceManager>(m_sdl_renderer);
    }
    catch (const std::exception &e) {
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
    while (m_is_running) {
        SDL_Event event;
        SDL_PollEvent(&event);
        if (event.type == SDL_EVENT_QUIT) { m_is_running = false; }
        // todo:
        m_game_clock->update();
        if (currentScene__) { currentScene__->update(static_cast<float>(m_game_clock->getDeltaTime() * 1000)); }
        m_render_mgr->render();
    }

    cleanup();
}

void GameApp::cleanup()
{
    m_is_running = false;
    m_resource_manager.reset();
    m_game_clock.reset();
    if (m_sdl_renderer) {
        SDL_DestroyRenderer(m_sdl_renderer);
        spdlog::debug("app clean renderer");
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        spdlog::debug("app clean window");
    }
    SDL_Quit();
}