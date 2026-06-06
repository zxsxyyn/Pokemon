#pragma once

#include <unordered_map>
#include "component.h"
#include "engine/render/Animation.h"

class AnimationComponent : public Component
{
    std::unordered_map<std::string, Animation> animations__;

public:
    AnimationComponent() = default;

    void addAnimation(Animation const &_Ani);

    void init() override;
    void update(float _Dt) override;
    void render() override;
};