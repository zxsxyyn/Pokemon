#include "Scene.h"

#include <memory>
#include <spdlog/spdlog.h>
#include <sstream>
#include "engine/object/GameObject.h"
#include "engine/core/Context.h"
#include "engine/core/TileOccupancyGrid.h"

Scene::Scene(std::string const &_Name)
    : name_(_Name)
{}

Scene::~Scene() = default;

void Scene::addGameObject(std::unique_ptr<GameObject> obj)
{
    // 注册到瓦片占用表
    auto &grid = g_ctx->getTileOccupancyGrid();
    grid.registerObject(obj.get());

    objects_.push_back(std::move(obj));
}

void Scene::removeGameObject(GameObject *obj)
{
    auto it = std::remove_if(objects_.begin(), objects_.end(), [obj](const std::unique_ptr<GameObject> &p) {
        return p.get() == obj;
    });
    objects_.erase(it, objects_.end());
}

void Scene::safeRemoveGameObject(GameObject *obj)
{
    // 标记为需要移除
    obj->setNeedRemove(true);
}

const std::vector<std::unique_ptr<GameObject>> &Scene::getGameObjects() const { return objects_; }

GameObject *Scene::findGameObjectByName(const std::string &name) const
{
    for (const auto &obj : objects_) {
        if (obj->name() == name) return obj.get();
    }
    return nullptr;
}

std::unique_ptr<GameObject> Scene::takeGameObject(const std::string &_Name)
{
    auto it = std::find_if(objects_.begin(), objects_.end(), [&_Name](const std::unique_ptr<GameObject> &obj) {
        return obj->name() == _Name;
    });
    if (it != objects_.end()) {
        auto obj = std::move(*it);
        objects_.erase(it);
        return obj;
    }
    return nullptr;
}

void Scene::update(float dt)
{
    bool need_cleanup = false;
    for (const auto &obj : objects_) {
        if (!obj) {
            spdlog::warn("尝试访问空的游戏对象指针，跳过该对象");
            continue;
        }
        if (obj->isNeedRemove()) {
            obj->cleanup();
            need_cleanup = true;
        }
    }

    if (need_cleanup) {
        // 清理资源后，实际移除标记为需要移除的游戏对象
        objects_.erase(
            std::remove_if(
                objects_.begin(),
                objects_.end(),
                [](const std::unique_ptr<GameObject> &obj) { return !obj || obj->isNeedRemove(); }),
            objects_.end());
    }

    // 更新所有游戏对象
    for (const auto &obj : objects_) {
        if (obj && !obj->isNeedRemove()) { obj->update(dt); }
    }
}

void Scene::handleInput()
{
    if (!isEnableInput()) return;
    for (const auto &obj : objects_) {
        if (obj && !obj->isNeedRemove()) { obj->handleInput(); }
    }
}

void Scene::cleanup()
{
    for (const auto &obj : objects_) {
        if (obj) { obj->cleanup(); }
    }
    objects_.clear();
}

std::string Scene::desc() const
{
    std::stringstream ss;
    ss << "Scene: " << name_ << " has object num: " << objects_.size() << '[' << std::endl;
    for (const auto &obj : objects_) { ss << obj->desc() << std::endl; }
    ss << ']';
    return ss.str();
}