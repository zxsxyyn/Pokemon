#pragma once

#include "engine/core/InputManager.h"
class Renderer;
class RenderManager;
class ResourceManager;
class Camera;

class Context
{
public:
    Context(
        Renderer        *renderer,
        RenderManager   *render_manager,
        ResourceManager *resource_manager,
        InputManager    *_Input,
        Camera          *camera)
        : renderer__(renderer)
        , renderManager__(render_manager)
        , resourceManager__(resource_manager)
        , inputManger__(_Input)
        , camera__(camera)
    {}

    RenderManager   &getRenderManager() const { return *renderManager__; }
    ResourceManager &getResourceManager() const { return *resourceManager__; }
    Camera          &getCamera() const { return *camera__; }
    Renderer        &getRenderer() const { return *renderer__; }
    InputManager    &getInput() const { return *inputManger__; }

private:
    Renderer        *renderer__;
    RenderManager   *renderManager__;
    ResourceManager *resourceManager__;
    InputManager    *inputManger__;
    Camera          *camera__;
};

extern Context *g_ctx;  // 全局上下文指针，供组件访问全局资源和服务