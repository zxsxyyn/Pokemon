#pragma once

#include <SDL3/SDL_rect.h>
#include <string>
#include <unordered_map>

class Config
{
public:
    int windowWidth  = 480;
    int windowHeight = 336;

    int   fontSize  = 24;
    float charDelay = 50.f;

    std::string dialogTexture = "../tilemap/Emerald Essentials/ui/dialog.png";
    std::string fontPath      = "../tilemap/Emerald Essentials/font/NanoDyongSong.ttf";
    std::string arrrowTexture = "../tilemap/Emerald Essentials/ui/arrow.png";

    std::unordered_map<std::string, std::string> mapActionKey
        = { { "left", "a" }, { "right", "d" }, { "up", "w" }, { "down", "s" }, { "J", "j" } };
};