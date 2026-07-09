#include <memory>
#include <spdlog/spdlog.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>

#include "engine/resource/ResourceManager.h"
#include "engine/render/Camera.h"
#include "engine/render/Renderer.h"
#include "engine/render/RenderManager.h"
#include "engine/scene/Scene.h"
#include "engine/scene/SceneManager.h"

#include "GameApp.h"
#include "Context.h"
#include "Config.h"
#include "GameClock.h"
#include "InputManager.h"
#include "TileOccupancyGrid.h"
#include "DialogBox.h"
#include "engine/cmd/InteractionEngine.h"

Context *g_ctx = nullptr;  // 定义全局上下文指针

GameApp::GameApp() = default;

GameApp::~GameApp()
{
    cleanup();
    delete g_ctx;
    spdlog::info("Game Normal Quit...");
}

bool GameApp::init()
{
    config__       = std::make_unique<Config>();
    inputManager__ = std::make_unique<InputManager>(*config__.get());

    if (!initSDL()) return false;
    if (!initResourceManager()) return false;
    if (!initGameClock()) return false;

    renderManager__     = std::make_unique<RenderManager>();
    renderer__          = std::make_unique<Renderer>(sdlRenderer__, resourceManager__.get());
    camera__            = std::make_unique<Camera>();
    sceneManager__      = std::make_unique<SceneManager>();
    tileOccupancyGrid__ = std::make_unique<TileOccupancyGrid>(0, 0);
    dialogBox__         = std::make_unique<DialogBox>(*config__, *resourceManager__, *renderManager__);
    interactionEngine__ = std::make_unique<InteractionEngine>();

    g_ctx = new Context(
        renderer__.get(),
        renderManager__.get(),
        resourceManager__.get(),
        inputManager__.get(),
        camera__.get(),
        sceneManager__.get(),
        tileOccupancyGrid__.get(),
        dialogBox__.get(),
        interactionEngine__.get());
    return true;
}

bool GameApp::initSDL()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        spdlog::error("SDL_Init failed: {}", SDL_GetError());
        return false;
    }

    window__ = SDL_CreateWindow("Pokemon Demo", config__->windowWidth, config__->windowHeight, SDL_WINDOW_RESIZABLE);

    if (!window__) {
        spdlog::error("SDL_CreateWindow failed: {}", SDL_GetError());
        return false;
    };

    sdlRenderer__ = SDL_CreateRenderer(window__, nullptr);
    if (!sdlRenderer__) {
        spdlog::error("SDL_CreateRenderer failed: {}", SDL_GetError());
        return false;
    }

    return true;
}

bool GameApp::initResourceManager()
{
    try {
        resourceManager__ = std::make_unique<ResourceManager>(sdlRenderer__);
    }
    catch (const std::exception &e) {
        spdlog::error("Failed to initialize ResourceManager: {}", e.what());
        return false;
    }
    return true;
}

bool GameApp::initGameClock()
{
    gameClock__ = std::make_unique<GameClock>();
    gameClock__->setTargetFPS(120);
    return true;
}

void GameApp::run()
{
    while (isRunning__) {
        inputManager__->update();
        if (inputManager__->isShouldQuit()) break;

        dialogBox__->handleInput();
        sceneManager__->handleInput();
        camera__->update();
        gameClock__->update();
        float dt = static_cast<float>(gameClock__->getDeltaTime() * 1000);

        interactionEngine__->update(dt);
        dialogBox__->update(dt);
        sceneManager__->update(dt);

        renderManager__->render();
    }
}

void GameApp::cleanup()
{
    isRunning__ = false;
    sceneManager__->cleanup();

    resourceManager__.reset();
    gameClock__.reset();
    if (sdlRenderer__) {
        SDL_DestroyRenderer(sdlRenderer__);
        spdlog::debug("app clean renderer");
    }
    if (window__) {
        SDL_DestroyWindow(window__);
        spdlog::debug("app clean window");
    }
    SDL_Quit();
}