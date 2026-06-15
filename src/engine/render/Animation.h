#pragma once

#include <cstddef>
#include <vector>
#include <string>
#include "SDL3/SDL_rect.h"

struct AnimationFrame
{
    SDL_FRect srcRect;
    float     duration;  // 该帧持续时间
};

class Animation
{
public:
    Animation(std::string const &_Texture, std::string const &_Name, bool _Loop)
        : texture__(_Texture)
        , name__(_Name)
        , loop__(_Loop)
    {}
    Animation(std::string const &_Texture)
        : texture__(_Texture)
    {}
    Animation() = default;

    void addFrame(const AnimationFrame &_Frame);

    const AnimationFrame &getFrameBy(float _Time) const;
    const AnimationFrame &getFrameBy(int _Index) const { return frames__[_Index]; }
    const AnimationFrame &firstFrame() const { return frames__[0]; }
    const AnimationFrame &lastFrame() const { return frames__[frames__.size() - 1]; }
    size_t                frameCount() const { return frames__.size(); }

    bool isLoop() const { return loop__; }

    const std::vector<AnimationFrame> &frames() const { return frames__; }

    std::string name() const { return name__; }
    std::string texture() const { return texture__; }
    float       totalDuration() const { return totalDuration__; }

private:
    std::string                 texture__;
    std::string                 name__;
    bool                        loop__ = true;
    std::vector<AnimationFrame> frames__;
    float                       totalDuration__ = 0.f;
};