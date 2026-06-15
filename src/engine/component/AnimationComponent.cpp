#include "AnimationComponent.h"

#include <optional>
#include <string>
#include <spdlog/spdlog.h>
#include <utility>

#include "engine/object/GameObject.h"
#include "engine/render/Animation.h"

#include "SpriteComponent.h"

void AnimationComponent::init()
{
    ownerSprite__ = owner_->getComponent<SpriteComponent>();
    if (!ownerSprite__) { spdlog::info("{}动画获取Object组件的精灵图为空,建议调整添加顺序"); }
}

void AnimationComponent::update(float _Dt)
{
    if (!isPlaying__ || !current__ || !ownerSprite__) { return; }

    animationTimer__ += _Dt;
    auto &ret = current__->getFrameBy(animationTimer__);

    ownerSprite__->setSourceRect(ret.srcRect);
    if (!current__->isLoop() && animationTimer__ >= current__->totalDuration()) {
        isPlaying__ = false;

        if (onFinished__) {
            onFinished__();
            onFinished__ = nullptr;  // 清空回调
        }
    }
}

void AnimationComponent::playAnimation(std::string const &_Ani, CallBack _OnFinished)
{
    if (!ownerSprite__) return;

    if (auto it = animations__.find(_Ani); it != animations__.end()) {
        animationTimer__ = 0.f;  // 新的动画 重置计时器
        isPlaying__      = true;
        current__        = &animations__[_Ani];
        onFinished__     = std::move(_OnFinished);
    }
}

void AnimationComponent::addAnimation(Animation const &_Ani) { animations__.emplace(_Ani.name(), _Ani); }

bool AnimationComponent::isAnimationFinished() const
{
    if (!current__ || current__->isLoop()) return false;
    return animationTimer__ >= current__->totalDuration();
}

void AnimationComponent::setAnimationFrame(AnimationFrame const &_Frame)
{
    if (!ownerSprite__) return;
    ownerSprite__->setSourceRect(_Frame.srcRect);
}

std::optional<Animation> AnimationComponent::getAnimation(std::string const &_Name) const
{
    if (auto it = animations__.find(_Name); it != animations__.end()) return it->second;
    return std::nullopt;
}