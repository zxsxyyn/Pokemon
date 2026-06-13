#pragma once

#include "engine/utils/math.h"
#include "Component.h"

class TransformComponent;

class CollisionComponent : public Component
{
    TransformComponent *transformComponent__ = nullptr;
    glm::vec2           size__;
    glm::vec2           offset__;
    bool isTrigger__ = false;  // true 表示为触发器(不会对于碰撞体进行物理计算)，false 表示为碰撞体(会进行物理计算)
    bool enable      = true;

public:
    CollisionComponent(glm::vec2 const &_Size, glm::vec2 const &_Offset = glm::vec2(0, 0), bool _IsTrigger = false)
        : size__(_Size)
        , offset__(_Offset)
        , isTrigger__(_IsTrigger)
    {}

    void setEnable(bool enable) { this->enable = enable; }
    bool isEnable() const { return enable; }
    Rect getCollisionBox() const;
    bool isTrigger() const { return isTrigger__; }

    void init() override;
    void update(float) override {};
};