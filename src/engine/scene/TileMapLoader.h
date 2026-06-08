#pragma once

#include <filesystem>
#include <json/value.h>
#include <string>
#include <json/json.h>
#include <tuple>
#include <vector>

#include "engine/component/TileMapComponent.h"
#include "engine/object/GameObject.h"

class Scene;

class TileMapLoader
{
private:
    int m_width      = 0;  // 地图宽度（以瓦片为单位）
    int m_height     = 0;  // 地图高度（以瓦片为单位）
    int m_tileWidth  = 0;  // 瓦片宽度（以像素为单位）
    int m_tileHeight = 0;  // 瓦片高度（以像素为单位）

    std::map<int, Json::Value> m_tilesets;  // 瓦片集数据，key: first_gid，value: 瓦片集信息
    std::filesystem::path      m_path;

public:
    TileMapLoader() = default;

    /**
     * @brief 从指定路径加载地图数据，并将其转换为游戏对象添加到场景中
     * @param filePath 地图数据文件的路径
     * @param scene 要加载地图的场景对象
     * @return 加载成功返回true，失败返回false
     */
    bool loadMap(const std::string &_Path, Scene &_Scene);

private:
    bool loadTilesets(Json::Value const &_Tilesets);
    bool loadTileLayer(Json::Value const &_Layers, Scene &_Scene);
    bool loadObjectLayer(Json::Value const &_Layers, Scene &_Scene);

    std::tuple<Json::Value, int> getTileSetAndLocalId(int _Gid) const;
    SDL_FRect                    getSrcRectBy(int _Id, Json::Value const &_TileJs);
    TileInfo                     loadTileInfoBy(int _Id, Json::Value const &_TileJs);
    void                         loadObjectTransform(Json::Value const &_Js, GameObject &_Obj);
    void                         loadObjectSprite(int _Gid, GameObject &_Obj);
    void                         loadObjectAnimations(std::vector<std::string> const &_Paths, GameObject &_Obj);
    void                         loadObjectProperties(int _Gid, Json::Value const &_Properties, GameObject &_Obj);
};
