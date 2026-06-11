#include "MoveComponent.h"

#include <glm/detail/func_geometric.hpp>
#include "engine/object/GameObject.h"
#include "engine/component/TransformComponent.h"
#include "spdlog/spdlog.h"

void MoveComponent::init() { transform__ = owner_->getComponent<TransformComponent>(); }

void MoveComponent::update(float _Dt)
{
    glm::vec2 offset = _Dt * velocity__;

    bool  needAjust = false;
    float x         = glm::length(offset);
    displacement__ += x;
    if (displacement__ > step__) {
        x -= (displacement__ - step__);
        displacement__ = 0.f;
        needAjust      = true;
    }

    if (transform__ && x > 0) {
        auto n = glm::normalize(offset);
        transform__->translate(n * x);
        if (needAjust) {  // 完成一格移动需要进行位置修正，使人物始终位于格子上
            auto pos = transform__->position();
            transform__->setPosition({ std::round(pos.x), std::round(pos.y) });
        }
    }

    stepOver__ = displacement__ == 0.f;
    // spdlog::info("displacement: {}", displacement__);
}