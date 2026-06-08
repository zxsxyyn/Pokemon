#pragma once

#include <string>
#include <unordered_map>
#include "component.h"
#include "engine/render/Animation.h"

class SpriteComponent;

class AnimationComponent : public Component
{
    std::unordered_map<std::string, Animation> animations__;             // 某个游戏对象的动画集
    SpriteComponent                           *ownerSprite__ = nullptr;  // 游戏对象的精灵图
    Animation                                 *current__     = nullptr;  // 当前正在播放的动画:目前只能同时播放一个动画
    float                                      animationTimer__;         // 动画计时器
    bool                                       isPlaying__ = false;

public:
    AnimationComponent()                      = default;
    AnimationComponent(AnimationComponent &&) = delete;

    void addAnimation(Animation const &_Ani);
    void playAnimation(std::string const &_Name);

    std::string currentAnimation() const { return current__ ? current__->name() : std::string{}; }
    bool        isPlaying() const { return isPlaying__; };
    bool        isAnimationFinished() const;

    void init() override;
    void update(float _Dt) override;
};