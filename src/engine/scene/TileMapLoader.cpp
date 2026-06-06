#include "TileMapLoader.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <json/reader.h>
#include <json/value.h>
#include <spdlog/spdlog.h>
#include <vector>
#include <set>

#include "Scene.h"
#include "engine/object/GameObject.h"
#include "engine/core/Context.h"
#include "engine/resource/ResourceManager.h"

namespace fs = std::filesystem;

bool TileMapLoader::loadMap(const std::string &file_path, Scene &scene)
{
    try {
        std::ifstream f(file_path);
        if (!f.is_open()) { return false; }
        m_path = fs::path(file_path).parent_path();

        Json::Value             root;
        Json::CharReaderBuilder rb;
        std::string             errs;
        Json::parseFromStream(rb, f, &root, &errs);

        m_height     = root["height"].asInt();
        m_width      = root["width"].asInt();
        m_tileWidth  = root["tilewidth"].asInt();
        m_tileHeight = root["tileheight"].asInt();

        bool ret = loadTilesets(root["tilesets"]);
        if (!ret) { return false; }
        return loadTileLayer(root["layers"], scene);
    }
    catch (const std::exception &exc) {
        spdlog::error("loadmap error: {}", exc.what());
        return false;
    }
}

bool TileMapLoader::loadTilesets(Json::Value const &_Tilesets)
{
    for (const auto &ts : _Tilesets) {
        // 获取瓦片集的first_gid和source路径
        int  firstGid = ts["firstgid"].asInt();
        auto source   = ts["source"].asString();
        auto path     = m_path / source;

        std::ifstream ts_json(path);
        if (!ts_json.is_open()) {
            spdlog::error("Failed to open tileset file: {}", ts["source"].asString());
            return false;
        }

        // 解析瓦片集JSON数据
        Json::Value             ts_data;
        Json::CharReaderBuilder readerBuilder;
        std::string             errs;
        if (!Json::parseFromStream(readerBuilder, ts_json, &ts_data, &errs)) {
            spdlog::error("Failed to parse tileset JSON: {}", errs);
            return false;
        }

        // 存储瓦片集数据，key为first_gid
        ts_data["sourcePath"] = path.parent_path().string();
        m_tilesets[firstGid]  = ts_data;
    }
    return true;
}

bool TileMapLoader::loadTileLayer(Json::Value const &_Layers, Scene &_Scene)
{
    std::set<std::string>                  imgSource;
    std::vector<TileMapComponent::Layer_T> layers;
    for (auto &layer : _Layers) {
        if (!layer.isMember("data")) continue;
        int w     = layer["width"].asInt();
        int h     = layer["height"].asInt();
        int depth = layer["properties"][0]["value"].asInt();  // 获取渲染层级

        layers.emplace_back();
        auto &cur = layers.back();
        cur.first.reserve(w * h);
        cur.second = depth;

        for (auto &tile : layer["data"]) {
            int gid = tile.asInt();
            //  根据gid找到对应的瓦片集和瓦片信息
            auto it = m_tilesets.upper_bound(gid);
            if (it != m_tilesets.begin()) {
                --it;
                const Json::Value &ts      = it->second;
                int                localId = gid - it->first;
                // TileType           type    = loadTileTypeBy(localId, ts["tiles"]);
                // Sprite             s       = loadSpriteBy(localId, ts);
                // cur.first.push_back({ type, s });
                cur.first.push_back(loadTileInfoBy(localId, ts));

                fs::path path(ts["sourcePath"].asString());
                imgSource.emplace((path / ts["image"].asString()).string());
            }
            else {
                cur.first.push_back(TileInfo{});
            }
        }
    }

    // 加载texture
    for (auto &source : imgSource) {
        auto ret = g_ctx->getResourceManager().loadTexture(source);
        if (!ret) { return false; }
    }

    // 创建TileMapComponent并添加到场景中
    auto obj = std::make_unique<GameObject>("..");
    obj->addComponent<TileMapComponent>(
        glm::ivec2{ m_width, m_height },
        glm::ivec2{ m_tileWidth, m_tileHeight },
        std::move(layers));
    _Scene.addGameObject(std::move(obj));

    return true;
}

TileType TileMapLoader::loadTileTypeBy(int _Id, Json::Value const &_tileJs)
{
    for (const auto &data : _tileJs) {
        if (data["id"] == _Id && data.isMember("properties")) {
            std::string type_str = data["properties"][0]["value"].asString();
            if (type_str == "Solid") return TileType::SOLID;
            // 可以根据需要添加更多类型
        }
    }
    return TileType::NONE;
}

Sprite TileMapLoader::loadSpriteBy(int _Id, Json::Value const &_tileJs)
{
    // 根据local_id计算瓦片在瓦片集中的位置，并创建Sprite对象
    int      columns = _tileJs["columns"].asInt();
    int      x       = (_Id % columns) * m_tileWidth;
    int      y       = (_Id / columns) * m_tileHeight;
    fs::path path    = _tileJs["sourcePath"].asString();

    return Sprite(
        (path / _tileJs["image"].asString()).string(),
        SDL_FRect{ static_cast<float>(x),
                   static_cast<float>(y),
                   static_cast<float>(m_tileWidth),
                   static_cast<float>(m_tileWidth) });
}

TileInfo TileMapLoader::loadTileInfoBy(int _Id, Json::Value const &_TileJs)
{
    TileInfo ret;
    auto    &tiles     = _TileJs["tiles"];
    fs::path path      = _TileJs["sourcePath"].asString();
    auto     textureId = (path / _TileJs["image"].asString()).string();

    for (const auto &data : tiles) {
        if (data["id"] != _Id) continue;
        if (data.isMember("properties")) {
            std::string type_str = data["properties"][0]["value"].asString();
            if (type_str == "Solid") ret.type = TileType::SOLID;
            // 可以根据需要添加更多类型
        }
        if (data.isMember("animation")) {
            Animation ani(textureId);
            auto     &aniJs = data["animation"];
            for (auto &frame : aniJs) {
                ani.addFrame(
                    AnimationFrame{ getSrcRectBy(frame["tileid"].asInt(), _TileJs),
                                    static_cast<float>(frame["duration"].asInt()) });
            }
            ret.sprite.emplace<Animation>(ani);
            return ret;
        }
        break;
    }

    Sprite sp(textureId, getSrcRectBy(_Id, _TileJs));
    ret.sprite.emplace<Sprite>(std::move(sp));
    return ret;
}

SDL_FRect TileMapLoader::getSrcRectBy(int _Id, Json::Value const &_TileJs)
{
    int columns = _TileJs["columns"].asInt();
    int x       = (_Id % columns) * m_tileWidth;
    int y       = (_Id / columns) * m_tileHeight;

    return SDL_FRect{ static_cast<float>(x),
                      static_cast<float>(y),
                      static_cast<float>(m_tileWidth),
                      static_cast<float>(m_tileWidth) };
}