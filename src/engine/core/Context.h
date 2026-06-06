#pragma once

class Renderer;
class RenderManager;
class ResourceManager;
class Camera;

class Context
{
public:
    Context(Renderer* renderer, RenderManager* render_manager, ResourceManager* resource_manager, Camera* camera)
        : m_renderer(renderer), m_renderManager(render_manager), m_resourceManager(resource_manager), m_camera(camera) {}

    RenderManager& getRenderManager() const { return *m_renderManager; }
    ResourceManager& getResourceManager() const { return *m_resourceManager; }
    Camera& getCamera() const { return *m_camera; }
    Renderer& getRenderer() const { return *m_renderer; }

private:
    Renderer* m_renderer;
    RenderManager* m_renderManager;
    ResourceManager* m_resourceManager;
    Camera* m_camera;
};

extern Context* g_ctx; // 全局上下文指针，供组件访问全局资源和服务