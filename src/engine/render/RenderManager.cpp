#include "RenderManager.h"

#include "Renderer.h"
#include "engine/core/Context.h"
#include "engine/component/component.h"

void RenderManager::registerComponent(Component *component, int batch) { m_renderLayers[batch].push_back(component); }

void RenderManager::unregisterComponent(Component *component, int batch)
{
    auto &layer = m_renderLayers[batch];
    layer.erase(std::remove(layer.begin(), layer.end(), component), layer.end());
}

void RenderManager::render()
{
    auto &render = g_ctx->getRenderer();

    render.clearScreen();
    // 按照层级顺序渲染组件
    for (const auto &[batch, components] : m_renderLayers) {
        m_currentBatch = batch;  // 更新当前批次
        for (Component *component : components) {
            if (component) { component->render(); }
        }
    }

    render.present();
}