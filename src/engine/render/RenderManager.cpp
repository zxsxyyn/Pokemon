#include "RenderManager.h"
#include <algorithm>

#include "Renderable.h"
#include "Renderer.h"
#include "engine/core/Context.h"

void RenderManager::registerComponent(Renderable *_R, int _Batch, bool _NeedsSorting)
{
    auto &layer = m_renderLayers[_Batch];
    layer.components.push_back(_R);
    layer.needsSorting = _NeedsSorting;
}

void RenderManager::unregisterComponent(Renderable *_R, int _Batch)
{
    auto &layer = m_renderLayers[_Batch];
    layer.components.erase(std::remove(layer.components.begin(), layer.components.end(), _R), layer.components.end());
}

void RenderManager::render()
{
    auto &render = g_ctx->getRenderer();

    render.clearScreen();
    // 按照层级顺序渲染组件
    for (auto &[batch, layer] : m_renderLayers) {
        m_currentBatch = batch;  // 更新当前批次
        if (layer.needsSorting) {
            std::sort(layer.components.begin(), layer.components.end(), [](const Renderable *a, const Renderable *b) {
                return a && b && *a < *b;  // 使用Renderable的operator<进行排序
            });
        }
        for (auto r : layer.components) {
            if (r) { r->render(); }
        }
    }

    render.present();
}