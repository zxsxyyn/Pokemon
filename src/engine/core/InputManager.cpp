#include "InputManager.h"

#include <sstream>
#include <string>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_oldnames.h>
#include <spdlog/spdlog.h>

#include "Config.h"

InputManager::InputManager(Config const &_Cfg)
{
    for (auto const &act : _Cfg.mapActionKey) {
        auto keyCode                = SDL_GetScancodeFromName(act.second.c_str());
        auto ret                    = mapActionKey__.emplace(act.first, keyCode);
        mapActionState__[act.first] = ActionState::INACTIVE;
        mapKeyActions__[keyCode].emplace_back(act.first);
    }
}

void InputManager::update()
{
    for (auto &[act, state] : mapActionState__) {
        if (state == ActionState::PRESSED_THIS_FRAME) { state = ActionState::HELD_DOWN; }
        else if (state == ActionState::RELEASED_THIS_FRAME) {
            state = ActionState::INACTIVE;
        }
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) { __processEvent(event); }
}

bool InputManager::isActionDown(const std::string &_Action) const
{
    if (auto it = mapActionState__.find(_Action); it != mapActionState__.end()) {
        return it->second == ActionState::HELD_DOWN || it->second == ActionState::PRESSED_THIS_FRAME;
    }
    return false;
}

bool InputManager::isActionPressed(const std::string &_Action) const
{
    if (auto it = mapActionState__.find(_Action); it != mapActionState__.end()) {
        return it->second == ActionState::PRESSED_THIS_FRAME;
    }
    return false;
}

bool InputManager::isActionReleased(const std::string &_Action) const
{
    if (auto it = mapActionState__.find(_Action); it != mapActionState__.end()) {
        return it->second == ActionState::RELEASED_THIS_FRAME;
    }
    return false;
}

void InputManager::__processEvent(SDL_Event const &_Ev)
{
    switch (_Ev.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
    {
        if (auto it = mapKeyActions__.find(_Ev.key.scancode); it != mapKeyActions__.end()) {
            for (auto &act : it->second) { __updateActionState(act, _Ev.key.down, _Ev.key.repeat); }
        }
    } break;
    case SDL_EVENT_QUIT:
    {
        shouldQuit__ = true;
    } break;
    default: break;
    }
}

void InputManager::__updateActionState(std::string const &_Action, bool _Down, bool _Repeat)
{
    auto it = mapActionState__.find(_Action);
    if (it == mapActionState__.end()) {
        spdlog::warn("尝试更新不存在的动作");
        return;
    }

    if (_Down) { it->second = _Repeat ? ActionState::HELD_DOWN : ActionState::PRESSED_THIS_FRAME; }
    else {
        it->second = ActionState::RELEASED_THIS_FRAME;
    }
}

std::string InputManager::description() const
{
    std::stringstream ss;
    for (auto &[act, state] : mapActionState__) {
        if (state == ActionState::HELD_DOWN) { ss << act << "持续激活/n"; }
        else if (state == ActionState::PRESSED_THIS_FRAME) {
            ss << act << "激活/n";
        }
        else if (state == ActionState::RELEASED_THIS_FRAME) {
            ss << act << "释放/n";
        }
    }
    return ss.str();
}