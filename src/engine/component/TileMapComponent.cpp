#include "TileMapComponent.h"
#include <cstdint>
#include <tuple>

#include "../core/Context.h"
#include "../render/Renderer.h"
#include "../render/RenderManager.h"
#include "../render/Camera.h"

TileType_T TileMapComponent::getTileInfoAt(int _x, int _y) const
{
    // 超出边界
    if (_x < 0 || _x >= mapSize__.x || _y < 0 || _y >= mapSize__.y) { return TileType_T{}; }

    TileType_T ret;
    for (const auto &layer : tileLayers__) {
        ret.types__ |= static_cast<uint8_t>(layer.first[_y * mapSize__.x + _x].type);
    }
    return ret;
}

void TileMapComponent::init()
{
    // 向渲染管理器注册自己所在的渲染批次
    auto &render_manager = g_ctx->getRenderManager();
    for (const auto &layer : tileLayers__) { render_manager.registerComponent(this, layer.second); }
}

void TileMapComponent::render()
{
    auto &renderMgr = g_ctx->getRenderManager();
    auto &renderer  = g_ctx->getRenderer();
    auto &camera    = g_ctx->getCamera();

    // 根据当前的渲染批次找到所在的瓦片层
    auto batch = renderMgr.getCurrentBatch();
    auto it    = std::find_if(tileLayers__.begin(), tileLayers__.end(), [batch](const Layer_T &layer) {
        return layer.second == batch;
    });
    if (it == tileLayers__.end()) return;  // 当前批次没有对应的图层

    auto [left, right, top, bottom, offset] = __getRenderRange(camera);

    if (bottom > mapSize__.y) { bottom = mapSize__.y; }
    if (right > mapSize__.x) { right = mapSize__.x; }
    const auto &ty = it->first;
    for (auto y = top; y < bottom; ++y) {
        for (auto x = left; x < right; ++x) {
            auto  index = y * mapSize__.x + x;
            auto &tile  = ty[index];
            if (!tile.sprite.has_value()) continue;

            glm::vec2 p{ (x - left) * tileSize__.x, (y - top) * tileSize__.y };
            renderer.drawSpirit(tile.sprite.value(), p + offset);
        }
    }
}

void TileMapComponent::cleanup()
{
    // 取消在渲染管理器中的注册
    auto &render_manager = g_ctx->getRenderManager();
    for (const auto &layer : tileLayers__) { render_manager.unregisterComponent(this, layer.second); }
}

std::tuple<int, int, int, int, glm::vec2> TileMapComponent::__getRenderRange(Camera &_camera)
{
    auto viewPort = _camera.getViewPort();
    auto left     = static_cast<int>(viewPort.position.x) / 16;
    auto top      = static_cast<int>(viewPort.position.y) / 16;
    return { left,
             left + static_cast<int>(viewPort.size.x / tileSize__.x),
             top,
             top + static_cast<int>(viewPort.size.y / tileSize__.y),
             viewPort.position };
}