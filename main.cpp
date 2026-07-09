#include "src/engine/core/Context.h"
#include "src/engine/core/GameApp.h"
#define SDL_MAIN_HANDLED
#include <spdlog/spdlog.h>

#include "src/engine/scene/TileMapLoader.h"
#include "src/engine/scene/Scene.h"
#include "src/engine/scene/SceneManager.h"
#include "src/game/player/PlayerComponent.h"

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
