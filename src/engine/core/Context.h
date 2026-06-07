#pragma once

class Renderer;
class RenderManager;
class ResourceManager;
class Camera;

class Context
{
public:
    Context(Renderer *renderer, RenderManager *render_manager, ResourceManager *resource_manager, Camera *camera)
        : renderer__(renderer)
        , m_renderManager(render_manager)
        , m_resourceManager(resource_manager)
        , camera__(camera)
    {}

    RenderManager   &getRenderManager() const { return *m_renderManager; }
    ResourceManager &getResourceManager() const { return *m_resourceManager; }
    Camera          &getCamera() const { return *camera__; }
    Renderer        &getRenderer() const { return *renderer__; }

private:
    Renderer        *renderer__;
    RenderManager   *m_renderManager;
    ResourceManager *m_resourceManager;
    Camera          *camera__;
};

extern Context *g_ctx;  // 全局上下文指针，供组件访问全局资源和服务