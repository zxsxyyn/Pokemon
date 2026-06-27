#include "TileMapComponent.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <tuple>
#include <variant>

#include "engine/core/Context.h"
#include "engine/render/Renderer.h"
#include "engine/render/RenderManager.h"
#include "engine/render/Camera.h"
#include "engine/core/TileOccupancyGrid.h"

std::optional<TileType_T> TileMapComponent::getTileInfoAt(glm::ivec2 const &_Pos) const
{
    // 超出边界
    if (_Pos.x < 0 || _Pos.y < 0) { return std::nullopt; }  // 负数需要额外处理
    int x = _Pos.x / tileSize__.x;
    int y = _Pos.y / tileSize__.y;
    if (x < 0 || x >= mapSize__.x || y < 0 || y >= mapSize__.y) { return std::nullopt; }

    TileType_T ret;
    for (const auto &layer : tileLayers__) {
        ret.types__ |= static_cast<uint8_t>(layer.first[y * mapSize__.x + x].type);
    }
    return ret;
}

void TileMapComponent::init()
{
    // 向渲染管理器注册自己所在的渲染批次
    auto &render_manager = g_ctx->getRenderManager();
    for (const auto &layer : tileLayers__) { render_manager.registerComponent(this, layer.second); }
    auto &grid = g_ctx->getTileOccupancyGrid();
    grid.reset(mapSize__.x, mapSize__.y);
    for (const auto &layer : tileLayers__) {
        for (int i = 0; i < mapSize__.x * mapSize__.y; ++i) {
            if (layer.first[i].type == TileType::SOLID) {
                grid.setSolid(glm::ivec2(i % mapSize__.x, i / mapSize__.x), true);
            }
        }
    }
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
    if (top < 0) { top = 0; }
    if (left < 0) { left = 0; }

    const auto &ty = it->first;
    for (auto y = top; y < bottom; ++y) {
        for (auto x = left; x < right; ++x) {
            auto  index = y * mapSize__.x + x;
            auto &tile  = ty[index];

            glm::vec2 pos{ (x - left) * tileSize__.x, (y - top) * tileSize__.y };
            glm::vec2 renderPos = pos + offset;
            // 取整到整数像素，避免 GPU 光栅化时产生子像素缝隙
            renderPos.x = std::floor(renderPos.x);
            renderPos.y = std::floor(renderPos.y);

            if (std::holds_alternative<Sprite>(tile.sprite)) {
                renderer.drawSpirit(std::get<Sprite>(tile.sprite), renderPos);
            }
            else if (std::holds_alternative<Animation>(tile.sprite)) {
                const auto &anima = std::get<Animation>(tile.sprite);
                renderer.drawSpirit(Sprite{ anima.texture(), anima.getFrameBy(animationTime__).srcRect }, renderPos);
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
    if (left < 0) { left = 0; }
    auto top = static_cast<int>(viewPort.position.y) / tileSize__.y;
    if (top < 0) { top = 0; }

    return { left,
             left + static_cast<int>(std::ceil(viewPort.size.x / tileSize__.x)) + 5,
             top,
             top + static_cast<int>(std::ceil(viewPort.size.y / tileSize__.y)) + 5,
             glm::vec2{ left * tileSize__.x, top * tileSize__.y } - _camera.getPosition() };
}

size_t TileMapComponent::getIndexAt(glm::vec2 const &_Pos) const
{
    int x = static_cast<int>(_Pos.x / tileSize__.x);
    int y = static_cast<int>(_Pos.y / tileSize__.y);
    if (x < 0 || x >= mapSize__.x || y < 0 || y >= mapSize__.y) { return -1; }
    return y * mapSize__.x + x;
}