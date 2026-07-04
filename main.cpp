#include "src/engine/core/Context.h"
#include "src/engine/core/GameApp.h"
#include <SDL3/SDL_error.h>
#include <memory>
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <json/json.h>
#include <spdlog/spdlog.h>

#include "src/engine/scene/TileMapLoader.h"
#include "src/engine/scene/Scene.h"
#include "src/engine/scene/SceneManager.h"
#include "src/game/player/PlayerComponent.h"
#include <magic_enum/magic_enum.hpp>

int main(int argc, char *argv[])
{
    GameApp app;
    if (!app.init()) { return 1; }

    TileMapLoader ld;
    auto          scene = std::make_unique<Scene>("GameScene");
    auto          sc    = scene.get();
    g_ctx->getSceneManager().requestPushScene(std::move(scene));

    bool ret = ld.loadMap("D:\\coding\\pokemon_demo\\tilemap\\WeiBaiZhen.tmj", *sc);

    auto yao = sc->findGameObjectByName("Yao");
    yao->addComponent<PlayerComponent>();

    if (ret) { spdlog::info("load map success"); }
    else {
        return -1;
    }

    app.run();

    return 0;
}
