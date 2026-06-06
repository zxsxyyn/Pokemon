#include "TileMapComponent.h"
#include <cstdint>
#include <tuple>
#include <variant>

#include "engine/core/Context.h"
#include "engine/render/Renderer.h"
#include "engine/render/RenderManager.h"
#include "engine/render/Camera.h"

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

void TileMapComponent::update(float _Dt) { animationTime__ += _Dt; }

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

            glm::vec2 pos{ (x - left) * tileSize__.x, (y - top) * tileSize__.y };
            if (std::holds_alternative<Sprite>(tile.sprite)) {
                renderer.drawSpirit(std::get<Sprite>(tile.sprite), pos + offset);
            }
            else if (std::holds_alternative<Animation>(tile.sprite)) {
                const auto &anima = std::get<Animation>(tile.sprite);
                renderer.drawSpirit(Sprite{ anima.texture(), anima.getFrameBy(animationTime__).srcRect }, pos + offset);
            }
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
    auto left     = static_cast<int>(viewPort.position.x) / tileSize__.x;
    auto top      = static_cast<int>(viewPort.position.y) / tileSize__.y;

    return { left,
             left + static_cast<int>(std::ceil(viewPort.size.x / tileSize__.x)),
             top,
             top + static_cast<int>(std::ceil(viewPort.size.y / tileSize__.y)),
             glm::vec2{ left * tileSize__.x, top * tileSize__.y } - _camera.getPosition() };
}