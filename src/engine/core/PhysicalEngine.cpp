#include "PhysicalEngine.h"
#include <spdlog/spdlog.h>
#include "engine/component/PhysicalComponent.h"
#include "engine/component/TransformComponent.h"
#include "engine/component/CollisionComponent.h"
#include "engine/component/TileMapComponent.h"
#include "engine/object/GameObject.h"
#include "glm/detail/func_geometric.hpp"
#include "glm/detail/type_vec.hpp"

void PhysicalEngine::registerComponent(PhysicalComponent *_Component) { physicalComponents__.push_back(_Component); }

void PhysicalEngine::unregisterComponent(PhysicalComponent *_Component)
{
    physicalComponents__.erase(
        std::remove(physicalComponents__.begin(), physicalComponents__.end(), _Component),
        physicalComponents__.end());
}

void PhysicalEngine::update(float _Dt)
{
    for (auto &component : physicalComponents__) { checkCollisionWithTileMap(_Dt, component); }
    // todo : add collision with other physical components
}

void PhysicalEngine::checkCollisionWithTileMap(float _Dt, PhysicalComponent *_Component)
{
    // update position
    auto obj       = _Component->getOwner();
    auto transform = obj->getComponent<TransformComponent>();
    auto collision = obj->getComponent<CollisionComponent>()->getCollisionBox();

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

    if (_Component->stepOver__ && len > 0) {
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
    if (needAjust) { attachToTile(transform); }

    // 更新步长完成状态
    _Component->stepOver__ = totalDis == 0.0f;
}

void PhysicalEngine::attachToTile(TransformComponent *_Component)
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
