#pragma once

#include <optional>
#include <string>
#include <unordered_map>
#include <functional>
#include "component.h"
#include "engine/render/Animation.h"

class SpriteComponent;

class AnimationComponent : public Component
{
    std::unordered_map<std::string, Animation> animations__;             // 某个游戏对象的动画集
    SpriteComponent                           *ownerSprite__ = nullptr;  // 游戏对象的精灵图
    Animation                                 *current__     = nullptr;  // 当前正在播放的动画:目前只能同时播放一个动画
    float                                      animationTimer__ = 0.0f;  // 动画计时器
    bool                                       isPlaying__      = false;

public:
    using CallBack = std::function<void()>;

    AnimationComponent()                      = default;
    AnimationComponent(AnimationComponent &&) = delete;

    void                     addAnimation(Animation const &_Ani);
    void                     playAnimation(std::string const &_Name, CallBack _OnFinished = nullptr);
    void                     setAnimationFrame(const AnimationFrame &_Frame);  // 手动设置当前精灵图帧
    std::optional<Animation> getAnimation(std::string const &_Name) const;     // 获取某个动画

    std::string currentAnimation() const { return current__ ? current__->name() : std::string{}; }
    bool        isPlaying() const { return isPlaying__; };
    bool        isAnimationFinished() const;

    void init() override;
    void update(float _Dt) override;

private:
    CallBack onFinished__ = nullptr;  // 动画播放完毕的回调函数
};