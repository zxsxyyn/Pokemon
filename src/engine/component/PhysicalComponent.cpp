#include "PhysicalComponent.h"

#include <glm/detail/func_geometric.hpp>
#include <spdlog/spdlog.h>
#include "engine/object/GameObject.h"
#include "TransformComponent.h"

void PhysicalComponent::init()
{
    trans__ = owner_->getComponent<TransformComponent>();
    if (!trans__) { spdlog::error(" PhysicalComponent get TransformComponent err"); }
}

void PhysicalComponent::update(float _Dt)
{
    static float dis    = 0.f;
    const float  step   = 32.0f;
    glm::vec2    offset = _Dt * velocity__;

    stepOver__ = false;
    float x    = glm::length(offset);
    dis += x;
    if (dis > step) {
        stepOver__ = true;
        x -= (dis - step);
        dis = 0.f;
    }

    if (trans__ && x > 0) {
        auto n = glm::normalize(offset);
        trans__->translate(n * x);
        if (stepOver__) {
            auto pos = trans__->position();
            trans__->setPosition({ std::round(pos.x), std::round(pos.y) });
        }
    }
}