#pragma once

#include <cstddef>
#include <tuple>
#include <variant>
#include <vector>
#include <glm/vec2.hpp>
#include "engine/render/Sprite.h"
#include "engine/render/Animation.h"
#include "engine/render/Renderable.h"
#include "Component.h"

class Camera;

enum class TileType
{
    NONE  = 0x01,  // 无碰撞
    SOLID = 0x02,  // 含碰撞
};

struct TileInfo
{
    TileType                                        type = TileType::NONE;  // 瓦片类型
    std::variant<std::monostate, Sprite, Animation> sprite;                 // 瓦片的精灵信息, 空 / 静态瓦片 / 动态瓦片
};

class TileType_T
{
private:
    uint8_t types__ = static_cast<uint8_t>(TileType::NONE);
    friend class TileMapComponent;

public:
    bool hasSolid() const { return types__ & static_cast<uint8_t>(TileType::SOLID); }
};

class TileMapComponent : public Component, public Renderable
{
public:
    using Layer_T = std::pair<std::vector<TileInfo>, int>;  // 瓦片信息和渲染层级

    TileMapComponent(glm::ivec2 _mapSize, glm::ivec2 _tileSize, std::vector<Layer_T> _tileLayers)
        : mapSize__(_mapSize)
        , tileSize__(_tileSize)
        , tileLayers__(std::move(_tileLayers))
    {}

    // 获取指定位置的瓦片信息
    std::optional<TileType_T> getTileInfoAt(glm::ivec2 const &_Pos) const;
    glm::vec2                 tileSize() const { return tileSize__; }
    size_t                    getIndexAt(glm::vec2 const &_Pos) const;                 // 获取指定位置的瓦片索引
    size_t                    tileCount() const { return mapSize__.x * mapSize__.y; }  // 获取瓦片总数

    void init() override;
    void update(float) override;
    void render() override;
    void cleanup() override;

private:
    /**
     * @brief 根据相机位置获取当前要渲染的瓦片区域
     * @param _camera 相机
     * @return left, right, top, bottom, offset
     */
    std::tuple<int, int, int, int, glm::vec2> __getRenderRange(Camera &_camera);

private:
    glm::ivec2           mapSize__;   // 地图大小, 单位: 瓦片个数
    glm::ivec2           tileSize__;  // 瓦片大小, 单位: 像素
    std::vector<Layer_T> tileLayers__;
    float                animationTime__ = 0.f;  // 地形动画计时器
};