#include "Animation.h"
#include <spdlog/spdlog.h>
#include "glm/detail/func_common.hpp"

void Animation::addFrame(const AnimationFrame &_Frame)
{
    totalDuration__ += _Frame.duration;
    frames__.push_back(_Frame);
}

const AnimationFrame &Animation::getFrameBy(float _Time) const
{
    float currentTime = _Time;
    if (_Time > totalDuration__) {
        if (loop__) { currentTime = glm::mod(_Time, totalDuration__); }
        else
            return frames__.back();
    }

    float sum = 0.f;
    for (const auto &f : frames__) {
        sum += f.duration;
        if (sum >= currentTime) { return f; }
    }

    spdlog::warn("获取动画帧有误: name: {}", name__);
    return frames__.back();
}