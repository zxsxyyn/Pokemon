#include "RenderManager.h"
#include <algorithm>

#include "Renderer.h"
#include "engine/component/SpriteComponent.h"
#include "engine/core/Context.h"

void RenderManager::registerComponent(Component *component, int batch) { m_renderLayers[batch].push_back(component); }

void RenderManager::unregisterComponent(Component *component, int batch)
{
    auto &layer = m_renderLayers[batch];
    layer.erase(std::remove(layer.begin(), layer.end(), component), layer.end());
}

void RenderManager::render()
{
    auto &render = g_ctx->getRenderer();

    auto &objectBatch = m_renderLayers[0];
    std::sort(objectBatch.begin(), objectBatch.end(), [](const Component *a, const Component *b) {
        auto sp1 = dynamic_cast<const SpriteComponent *>(a);
        auto sp2 = dynamic_cast<const SpriteComponent *>(b);
        return sp1 && sp2 && sp1->position().y < sp2->position().y;
    });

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