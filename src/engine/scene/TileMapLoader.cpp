#include "TileMapLoader.h"

#include <exception>
#include <fstream>
#include <memory>
#include <string>
#include <string_view>
#include <set>
#include <magic_enum/magic_enum.hpp>
#include <spdlog/spdlog.h>
#include <utility>
#include "game/common/define.h"

#include "Scene.h"
#include "engine/cmd/Cmd.h"
#include "engine/component/AnimationComponent.h"
#include "engine/component/InteractableComponent.h"
#include "engine/component/SpriteComponent.h"
#include "engine/component/TileMapComponent.h"
#include "engine/component/TransformComponent.h"
#include "engine/object/GameObject.h"
#include "engine/core/Context.h"
#include "engine/resource/ResourceManager.h"
#include "engine/component/TriggerComponent.h"
#include "game/objects/teleport/DoorComponent.h"
#include "game/objects/teleport/ExitComponent.h"
#include "game/objects/teleport/StairwayComponent.h"

namespace fs = std::filesystem;

template <typename T>
static T GetProperty(Json::Value const &_Js, std::string_view _Name, T const &_Default)
{
    if (!_Js.isMember("properties")) return _Default;

    const Json::Value &properties = _Js["properties"];
    for (auto &item : properties) {
        if (item["name"].asString() == _Name) { return item["value"].as<T>(); }
    }

    return _Default;
}

template <typename T>
static std::vector<T>
GetListProperty(Json::Value const &_Js, std::string_view _Name, std::vector<T> const &_Default = std::vector<T>{})
{
    if (!_Js.isMember("properties")) return _Default;

    const Json::Value &properties = _Js["properties"];
    for (auto &item : properties) {
        if (item["name"].asString() == _Name && item["type"].asString() == "list") {
            std::vector<T> ret;
            auto           list = item["value"];
            for (auto &val : list) { ret.push_back(val.as<T>()); }
        }
    }

    return _Default;
}

static Json::Value ParseJsonFromFile(std::string const &_Path)
{
    std::ifstream           f(_Path);
    Json::Value             root;
    Json::CharReaderBuilder rb;
    std::string             errs;
    if (!Json::parseFromStream(rb, f, &root, &errs)) { spdlog::error("Parse JsonFile:{} Error:{} ", _Path, errs); }
    return root;
}

static Json::Value ParseJsonFromString(std::string const &_Str)
{
    Json::CharReaderBuilder builder;
    Json::Value             root;
    std::string             errs;

    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    bool                              success = reader->parse(_Str.c_str(), _Str.c_str() + _Str.size(), &root, &errs);

    if (!success) { spdlog::error("Parse Json String:{} error:{}", _Str, errs); }
    return root;
}

static SDL_FRect GetSourceRectById(int _Id, Json::Value const &_TileJs)
{
    int  columns = _TileJs["columns"].asInt();
    auto w       = _TileJs["tilewidth"].asInt();
    auto h       = _TileJs["tileheight"].asInt();
    int  x       = (_Id % columns) * w;
    int  y       = (_Id / columns) * h;

    return SDL_FRect{ static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), static_cast<float>(h) };
}

static Animation
GenObjectAnimation(std::string const &_Name, std::string const &_Texture, int _Id, Json::Value const &_Ts)
{
    Animation ret(_Texture, _Name, false);
    for (auto &tile : _Ts["tiles"]) {
        if (tile["id"].asInt() == _Id) {
            auto &aniJs = tile["animation"];
            for (auto &frame : aniJs) {
                ret.addFrame(
                    AnimationFrame{ GetSourceRectById(frame["tileid"].asInt(), _Ts),
                                    static_cast<float>(frame["duration"].asInt()) });
            }
            return ret;
        }
    }
    spdlog::warn("animation:{} load err", _Texture);
    return Animation{};
}

bool TileMapLoader::loadMap(const std::string &file_path, Scene &scene)
{
    try {
        m_path = fs::path(file_path).parent_path();

        auto root    = ParseJsonFromFile(file_path);
        m_height     = root["height"].asInt();
        m_width      = root["width"].asInt();
        m_tileWidth  = root["tilewidth"].asInt();
        m_tileHeight = root["tileheight"].asInt();
        auto name    = GetProperty<std::string>(root, "name", "default");

        if (!loadTilesets(root["tilesets"])) { return false; }
        if (!loadTileLayer(root["layers"], scene, name)) { return false; }
        if (!loadObjectLayer(root["layers"], scene)) { return false; }

        spdlog::info("load map success scene:{}", scene.desc());
        return true;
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

bool TileMapLoader::loadTileLayer(Json::Value const &_Layers, Scene &_Scene, std::string const &_Name)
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
    auto obj = std::make_unique<GameObject>(_Name);
    obj->addComponent<TileMapComponent>(
        glm::ivec2{ m_width, m_height },
        glm::ivec2{ m_tileWidth, m_tileHeight },
        std::move(layers));
    _Scene.addGameObject(std::move(obj));

    return true;
}

bool TileMapLoader::loadObjectLayer(Json::Value const &_Layers, Scene &_Scene)
{
    static bool flag = true;
    for (auto &layer : _Layers) {
        if (!layer.isMember("objects")) continue;
        auto &objects = layer["objects"];
        for (auto &obj : objects) {
            auto gameObj = std::make_unique<GameObject>(obj["name"].asString());
            int  gid     = obj["gid"].asInt();
            loadObjectTransform(obj, *gameObj);
            loadObjectSprite(gid, *gameObj);
            loadObjectProperties(gid, obj["properties"], *gameObj);
            if (gameObj->hasTag(Tag::PLAYER)) {
                if (flag) {
                    _Scene.addGameObject(std::move(gameObj));
                    flag = false;
                }
                else {
                    gameObj->cleanup();
                }
                continue;
            }
            _Scene.addGameObject(std::move(gameObj));
        }
    }
    return true;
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
            ret.type             = magic_enum::enum_cast<TileType>(type_str).value_or(TileType::NONE);
        }
        if (data.isMember("animation")) {
            Animation ani(textureId);
            auto     &aniJs = data["animation"];
            for (auto &frame : aniJs) {
                ani.addFrame(
                    AnimationFrame{ GetSourceRectById(frame["tileid"].asInt(), _TileJs),
                                    static_cast<float>(frame["duration"].asInt()) });
            }
            ret.sprite.emplace<Animation>(ani);
            return ret;
        }
        break;
    }

    Sprite sp(textureId, GetSourceRectById(_Id, _TileJs));
    ret.sprite.emplace<Sprite>(std::move(sp));
    return ret;
}

std::tuple<Json::Value, int> TileMapLoader::getTileSetAndLocalId(int _Gid) const
{
    auto it = m_tilesets.upper_bound(_Gid);
    if (it == m_tilesets.begin()) { return { Json::Value{}, 0 }; }
    return { std::prev(it)->second, _Gid - std::prev(it)->first };
}

void TileMapLoader::loadObjectSprite(int _Gid, GameObject &_Obj)
{
    if (_Gid == 0) return;
    auto [ts, localId] = getTileSetAndLocalId(_Gid);
    if (ts.empty()) return;
    auto path      = fs::path(ts["sourcePath"].asString());
    auto textureId = (path / ts["image"].asString()).string();
    _Obj.addComponent<SpriteComponent>(textureId, GetSourceRectById(localId, ts));

    g_ctx->getResourceManager().loadTexture(textureId);
}

void TileMapLoader::loadObjectProperties(int _Gid, Json::Value const &_Properties, GameObject &_Obj)
{
    for (auto &item : _Properties) {
        if (item["propertytype"] == "AnimationList") {
            auto [ts, _] = getTileSetAndLocalId(_Gid);
            if (ts.empty()) continue;
            auto path      = fs::path(ts["sourcePath"].asString());
            auto textureId = (path / ts["image"].asString()).string();

            auto str        = item["value"]["animations"].asString();
            auto animations = ParseJsonFromString(str);
            auto membs      = animations.getMemberNames();
            auto aniCom     = _Obj.addComponent<AnimationComponent>();
            for (auto &memb : membs) {
                aniCom->addAnimation(GenObjectAnimation(memb, textureId, animations[memb].asInt(), ts));
            }
        }
        else if (item["propertytype"] == "Tag") {
            auto tag = magic_enum::enum_cast<Tag>(item["value"].asString()).value_or(Tag::NONE);
            if (tag == Tag::TRIGGER) { _Obj.addComponent<TriggerComponent>(); }
            _Obj.addTag(tag);
        }
        else if (item["propertytype"] == "Door") {
            auto x   = static_cast<float>(item["value"]["x"].asInt());
            auto y   = static_cast<float>(item["value"]["y"].asInt());
            auto dir = magic_enum::enum_cast<Direction>(item["value"]["dir"].asString()).value_or(Direction::UP);

            _Obj.addComponent<DoorComponent>(glm::vec2(x, y), item["value"]["target"].asString(), dir);
        }
        else if (item["propertytype"] == "Exit") {
            auto x   = static_cast<float>(item["value"]["x"].asInt());
            auto y   = static_cast<float>(item["value"]["y"].asInt());
            auto dir = magic_enum::enum_cast<Direction>(item["value"]["dir"].asString()).value_or(Direction::DOWN);
            _Obj.addComponent<ExitComponent>(glm::vec2(x, y), item["value"]["target"].asString(), dir);
        }
        else if (item["propertytype"] == "Stairway") {
            auto x   = static_cast<float>(item["value"]["x"].asInt());
            auto y   = static_cast<float>(item["value"]["y"].asInt());
            auto dir = magic_enum::enum_cast<Direction>(item["value"]["dir"].asString()).value_or(Direction::DOWN);
            _Obj.addComponent<StairwayComponent>(glm::vec2(x, y), item["value"]["target"].asString(), dir);
        }
        else if (item["propertytype"] == "SpriteOffset") {
            auto x  = static_cast<float>(item["value"]["x"].asInt());
            auto y  = static_cast<float>(item["value"]["y"].asInt());
            auto tc = _Obj.getComponent<TransformComponent>();
            if (tc) { tc->translate(glm::vec2(-x, -y)); }
            auto sp = _Obj.getComponent<SpriteComponent>();
            if (sp) { sp->setOffset(glm::vec2(x, y)); }
        }
        else if (item["propertytype"] == "Interactable") {
            auto    cmdlist = item["value"]["onInteract"].asString();
            auto    cmds    = ParseJsonFromString(cmdlist);
            CmdList list;
            for (auto &cmd : cmds) {
                list.push_back(
                    Cmd{ magic_enum::enum_cast<CmdType>(cmd["type"].asString()).value_or(CmdType::NONE), cmd });
            }
            _Obj.addComponent<InteractableComponent>(std::move(list));
        }
    }
}

void TileMapLoader::loadObjectTransform(Json::Value const &_Js, GameObject &_Obj)
{
    float x = static_cast<float>(_Js["x"].asInt());
    int   h = _Js["height"].asInt();
    int   w = _Js["weight"].asInt();
    float y = static_cast<float>(_Js["y"].asInt() - h);
    _Obj.addComponent<TransformComponent>(glm::vec2(x, y));
}