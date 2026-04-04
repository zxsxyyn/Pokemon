#include "engine/GameApp.h"
#include "engine/GameClock.h"
#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <json/json.h>
#include <spdlog/spdlog.h>

int main(int argc, char* argv[])
{
    // (void)argc;
    // (void)argv;

    // //test jsoncpp
    // Json::Value root;
    // root["name"] = "SDL3 Test";

    // //test spdlog
    // spdlog::info("Hello from spdlog! JSON name: {}", root["name"].asString());

    // std::cerr << "Step 0: entering main\n";

    // // 1. 初始化 SDL
    // if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    //     std::cerr << "Step 1: SDL_Init failed: " << SDL_GetError() << "\n";
    //     return 1;
    // }
    // std::cerr << "Step 1: SDL_Init OK (version: " << SDL_GetVersion() << ")\n";

    // // 2. 测试 SDL_image 是否链接正常
    // std::cerr << "Step 2: SDL_image version: " << IMG_Version() << "\n";

    // // 3. 初始化 SDL_mixer
    // if (!MIX_Init()) {
    //     std::cerr << "Step 3: MIX_Init failed: " << SDL_GetError() << "\n";
    //     SDL_Quit();
    //     return 1;
    // }
    // std::cerr << "Step 3: MIX_Init OK\n";

    // // 4. 初始化 SDL_ttf
    // if (!TTF_Init()) {
    //     std::cerr << "Step 4: TTF_Init failed: " << SDL_GetError() << "\n";
    //     MIX_Quit();
    //     SDL_Quit();
    //     return 1;
    // }
    // std::cerr << "Step 4: TTF_Init OK\n";

    // // 5. 创建窗口
    // SDL_Window* window = SDL_CreateWindow(
    //     "SDL3 Test",
    //     800, 600,
    //     SDL_WINDOW_RESIZABLE);
    // if (!window) {
    //     std::cerr << "Step 5: SDL_CreateWindow failed: " << SDL_GetError() << "\n";
    //     TTF_Quit();
    //     MIX_Quit();
    //     SDL_Quit();
    //     return 1;
    // }
    // std::cerr << "Step 5: SDL_CreateWindow OK\n";

    // // 6. 创建 Renderer
    // SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    // if (!renderer) {
    //     std::cerr << "Step 6: SDL_CreateRenderer failed: " << SDL_GetError() << "\n";
    //     SDL_DestroyWindow(window);
    //     TTF_Quit();
    //     MIX_Quit();
    //     SDL_Quit();
    //     return 1;
    // }
    // std::cerr << "Step 6: SDL_CreateRenderer OK\n";

    // // 7. 简单事件循环（运行 2 秒后自动关闭，或点击关闭按钮退出）
    // bool running = true;
    // Uint64 start = SDL_GetTicks();
    // while (running) {
    //     SDL_Event e;
    //     while (SDL_PollEvent(&e)) {
    //         if (e.type == SDL_EVENT_QUIT) {
    //             running = false;
    //         }
    //     }
    //     // if (SDL_GetTicks() - start > 2000) {
    //     //     running = false;
    //     // }

    //     SDL_SetRenderDrawColor(renderer, 100, 149, 237, 255); // CornflowerBlue
    //     SDL_RenderClear(renderer);
    //     SDL_RenderPresent(renderer);
    // }

    // std::cerr << "Step 7: SDL3 test passed!\n";

    // // 清理
    // SDL_DestroyRenderer(renderer);
    // SDL_DestroyWindow(window);
    // TTF_Quit();
    // MIX_Quit();
    // SDL_Quit();

    GameApp app;

    if(!app.init())
    {
        spdlog::error("app init error!");
        return 1;
    }
    app.run();

    return 0;
}
