#include "CollisionComponent.h"

#include <spdlog/spdlog.h>
#include "engine/object/GameObject.h"
#include "engine/component/TransformComponent.h"

void CollisionComponent::init()
{
    transformComponent__ = owner_->getComponent<TransformComponent>();
    if (transformComponent__ == nullptr) { spdlog::warn("CollisionComponent: TransformComponent not found"); }
}

Rect CollisionComponent::getCollisionBox() const { return { transformComponent__->position() + offset__, size__ }; }