#pragma once

#include <unordered_map>
#include <string>
#include <vector>

#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_events.h>

enum class ActionState
{
    INACTIVE,            ///< @brief 动作未激活
    PRESSED_THIS_FRAME,  ///< @brief 动作在本帧刚刚被按下
    HELD_DOWN,           ///< @brief 动作被持续按下
    RELEASED_THIS_FRAME  ///< @brief 动作在本帧刚刚被释放
};

class Config;

class InputManager final
{
    friend class GameApp;
    bool                                                       shouldQuit__ = false;
    std::unordered_map<std::string, SDL_Scancode>              mapActionKey__;    // key:action,val:key_code
    std::unordered_map<SDL_Scancode, std::vector<std::string>> mapKeyActions__;   // key:key_code,val:actions
    std::unordered_map<std::string, ActionState>               mapActionState__;  // key:action,val:state

public:
    InputManager(Config const &_Cfg);
    InputManager(InputManager &&) = delete;

    bool isActionDown(std::string const &_Action) const;      // 动作是否处于按下状态
    bool isActionPressed(std::string const &_Action) const;   // 动作是否刚刚被按下
    bool isActionReleased(std::string const &_Action) const;  // 动作是否刚刚被释放

    std::string description() const;  // debug

private:
    void update();                                      // 更新动作状态
    bool isShouldQuit() const { return shouldQuit__; }  // 是否退出游戏了

    void __processEvent(SDL_Event const &_Ev);
    void __updateActionState(std::string const &_Action, bool _Down, bool _Repeat);
};