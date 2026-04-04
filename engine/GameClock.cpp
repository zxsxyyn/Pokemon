#include "GameClock.h"
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>

GameClock::GameClock()
{
    m_start_time = SDL_GetTicksNS();
    m_last_time = m_start_time;
}

void GameClock::setTargetFPS(Uint64 fps)
{
    m_target_fps = fps; 
    m_frame_time = 1.0 / m_target_fps;
}

double GameClock::getDeltaTime() const
{
    return m_delta_time * m_time_rate; 
}

double GameClock::getUnscaledDeltaTime() const
{
    return m_delta_time; 
}

void GameClock::setTimeRate(double rate)
{
    m_time_rate = rate; 
}

Uint64 GameClock::getRealFPS() const
{
    return static_cast<Uint64>(1/m_delta_time); 
}

Uint64 GameClock::getTargetFPS() const
{
    return m_target_fps; 
}

void GameClock::update()
{
    m_start_time = SDL_GetTicksNS();
    double delta_time = (m_start_time - m_last_time) / 1e9; //转换为ms
    m_last_time = m_start_time;
    
    if(m_frame_time > 0)
    {
        limitFPS(delta_time);
    }
    else
    {
        m_delta_time = std::min(delta_time,0.1);
    }
}

void GameClock::limitFPS(double delta_time)
{
    if(delta_time < m_frame_time)
    {
        Uint64 delay = static_cast<Uint64>((m_frame_time - delta_time) * 1e9);
        SDL_DelayNS(delay);
        m_delta_time = m_frame_time;
    }
    else
    {
        m_delta_time = std::min(delta_time,0.1);
    }
}