#include "src/engine/core/Context.h"
#include "src/engine/core/GameApp.h"
#include <iostream>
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
#include "src/engine/render/Camera.h"
#include "src/engine/component/PhysicalComponent.h"
#include "src/game/player/PlayerComponent.h"
#include <magic_enum/magic_enum.hpp>

enum class TestEnum
{
    RED,
    GREEN,
    BLUE
};

void unitTest()
{
    auto e = TestEnum::RED;
    spdlog::info("enum value: {}", magic_enum::enum_name(e));
}

void unitTest_LoadMap() {}

int main(int argc, char *argv[])
{
    unitTest();
    GameApp app;
    if (!app.init()) { return false; }
    // g_ctx->getCamera().setViewPort({ { 9.f * 32, 5.f * 32 }, { 15 * 32.f, 10 * 32.f } });

    TileMapLoader ld;
    auto          scene = std::make_unique<Scene>("GameScene");
    auto          sc    = scene.get();
    app.setCurrentScene(std::move(scene));

    bool ret = ld.loadMap("D:\\coding\\pokemon_demo\\tilemap\\WeiBaiZhen.tmj", *sc);

    // addplayer
    auto yao = sc->findGameObjectByName("Yao");
    // yao->addComponent<PhysicalComponent>();
    yao->addComponent<PlayerComponent>();

    if (ret) { spdlog::info("load map success"); }
    else {
        return -1;
    }

    app.run();

    return 0;
}
