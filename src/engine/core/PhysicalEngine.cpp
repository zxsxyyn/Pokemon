#include "PhysicalEngine.h"

#include <spdlog/spdlog.h>

#include "engine/component/PhysicalComponent.h"
#include "engine/component/TransformComponent.h"
#include "engine/component/CollisionComponent.h"
#include "engine/component/TileMapComponent.h"
#include "engine/object/GameObject.h"

void PhysicalEngine::registerComponent(PhysicalComponent *_Component) { physicalComponents__.push_back(_Component); }

void PhysicalEngine::unregisterComponent(PhysicalComponent *_Component)
{
    physicalComponents__.erase(
        std::remove(physicalComponents__.begin(), physicalComponents__.end(), _Component),
        physicalComponents__.end());
}

void PhysicalEngine::registerTileMap(TileMapComponent *_TileMapComponent)
{
    tileMapComponent__ = _TileMapComponent;
    tileMapObjects__.resize(_TileMapComponent->tileCount());
}

void PhysicalEngine::update(float _Dt)
{
    // 先获取每个object的位置
    for (auto &v : tileMapObjects__) { v.clear(); }
    __calcObjectsPostion();

    for (auto &component : physicalComponents__) { __checkCollisionWithTileMap(_Dt, component); }
    // todo : add collision with other physical components
}

void PhysicalEngine::__checkCollisionWithTileMap(float _Dt, PhysicalComponent *_Component)
{
    // update position
    auto obj = _Component->getOwner();
    if (!obj) return;
    auto transform = obj->getComponent<TransformComponent>();
    auto cc        = obj->getComponent<CollisionComponent>();
    if (!transform || !cc) return;
    auto collision = cc->getCollisionBox();

    if (!transform) { return; }

    auto v   = _Component->velocity();
    auto dis = v * _Dt;
    auto len = glm::length(dis);

    if (len == 0.0f) { return; }

    auto totalDis  = _Component->totalDistance__;
    bool needAjust = false;

    // 如果总距离超过步长，则需要进行修正
    totalDis += len;
    if (totalDis > _Component->step__) {
        needAjust = true;
        len -= totalDis - _Component->step__;
        totalDis = 0.0f;
    }

    if (cc->isEnable() && _Component->stepOver__ && len > 0) {
        // 进行碰撞检测
        glm::vec2 cp = collision.position;
        if (v.x > 0) { cp = collision.rightTop(); }
        else if (v.x < 0) {
            cp = collision.leftTop() - glm::vec2{ 1.0f, 0.f };
        }
        else if (v.y > 0) {
            cp = collision.leftBottom();
        }
        else if (v.y < 0) {
            cp = collision.leftTop() - glm::vec2{ 0.f, 1.f };
        }

        auto index = tileMapComponent__->getIndexAt(cp);
        if (index != -1) {
            for (auto no : tileMapObjects__[index]) {
                if (no != obj) {
                    auto noCollision = no->getComponent<CollisionComponent>();
                    auto noPs        = no->getComponent<PhysicalComponent>();
                    if (noCollision && noCollision->isEnable()) {
                        _Component->setCollision(true);
                        _Component->setVelocity({ 0.f, 0.f });
                        _Component->addCollision(no);
                        noPs->setCollision(true);
                        noPs->addCollision(obj);
                        spdlog::info("collision detected: {} {}", obj->name(), no->name());
                        return;
                    }
                }
            }
        }
        auto info = tileMapComponent__->getTileInfoAt(cp);
        if (!info.has_value() || info.value().hasSolid()) {
            _Component->setVelocity({ 0.f, 0.f });
            return;
        }
    }

    // 无碰撞 直接移动
    _Component->totalDistance__ = totalDis;
    transform->translate(glm::normalize(dis) * len);

    // 修正位置
    if (needAjust) { __attachToTile(transform); }

    // 更新步长完成状态
    _Component->stepOver__ = totalDis == 0.0f;
}

void PhysicalEngine::__attachToTile(TransformComponent *_Component)
{
    auto tileSize = tileMapComponent__->tileSize();
    auto pos      = _Component->position();

    float x = std::round(pos.x / tileSize.x) * tileSize.x;
    float y = std::round(pos.y / tileSize.y) * tileSize.y;
    _Component->setPosition({ x, y });
    if (( int )_Component->position().x % 32 != 0) {
        spdlog::warn("修正有误: object pos: {} {}", _Component->position().x, _Component->position().y);
    }
}

void PhysicalEngine::__checkCollisionWithComponents()
{
    for (auto it = physicalComponents__.begin(); it != physicalComponents__.end(); ++it) {
        auto pc = *it;
        if (!pc) continue;
        auto obj = pc->getOwner();
        if (!obj) continue;
        auto cc = obj->getComponent<CollisionComponent>();
        if (!cc || !cc->isEnable()) continue;

        for (auto it2 = it + 1; it2 != physicalComponents__.end(); ++it2) {
            auto pc2 = *it2;
            if (!pc2) continue;
            auto obj2 = pc2->getOwner();
            if (!obj2) continue;
            auto cc2 = obj2->getComponent<CollisionComponent>();
            if (!cc2 || !cc2->isEnable()) continue;

            // todo : check collision
        }
    }
}

void PhysicalEngine::__calcObjectsPostion()
{
    // 先获取每个object的位置 并在tileMapObjects__中记录
    for (auto &component : physicalComponents__) {
        auto obj = component->getOwner();
        if (!obj) continue;
        auto transform = obj->getComponent<TransformComponent>();
        if (!transform) continue;
        auto cc = obj->getComponent<CollisionComponent>();
        if (!cc) continue;

        auto collision = cc->getCollisionBox();
        auto index1    = tileMapComponent__->getIndexAt(collision.leftTop());
        auto index2    = tileMapComponent__->getIndexAt(collision.rightTop());
        if (index1 != -1) { tileMapObjects__[index1].push_back(obj); }
        if (index2 != -1 && index2 != index1) { tileMapObjects__[index2].push_back(obj); }
    }
}