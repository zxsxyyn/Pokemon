#pragma once

#include <SDL3/SDL_stdinc.h>
class GameClock 
{
public:
    GameClock();
    void setTargetFPS(Uint64 fps);
    void update();
    double getDeltaTime() const;
    double getUnscaledDeltaTime() const;
    void setTimeRate(double rate);
    Uint64 getRealFPS() const;
    Uint64 getTargetFPS() const;

private:
    void limitFPS(double delta_time);

    Uint64 m_target_fps = 60;   //目标帧率
    Uint64 m_real_fps = 0;      //实际帧率
    double m_frame_time = 1.0/60;    //每帧的时间,单位秒
    double m_delta_time = 0;

    Uint64 m_last_time = 0;     //上次更新时间
    Uint64 m_start_time = 0;    //开始时间
    double m_time_rate = 1.0f;
};