#pragma once

#include <SDL3/SDL_stdinc.h>

class GameApp;

class GameClock
{
    friend class GameApp;

public:
    GameClock();

    // 设置目标帧率
    void setTargetFPS(Uint64 fps);

    // 设置时间流速倍率
    void setTimeRate(double rate);

    // 获取距离上一帧的时间差(含倍率)
    double getDeltaTime() const;

    // 获取距离上一帧的时间差(未乘倍率)
    double getUnscaledDeltaTime() const;

    // 获取实际帧率
    Uint64 getRealFPS() const;

    // 获取目标帧率
    Uint64 getTargetFPS() const;

private:
    void limitFPS(double delta_time);
    void update();

    Uint64 m_target_fps = 60;        // 目标帧率
    Uint64 m_real_fps   = 0;         // 实际帧率
    double m_frame_time = 1.0 / 60;  // 每帧的时间,单位秒
    double m_delta_time = 0;

    Uint64 m_last_time  = 0;  // 上次更新时间
    Uint64 m_start_time = 0;  // 开始时间
    double m_time_rate  = 1.0f;
};