#pragma once

#include <string>
#include <unordered_map>

class Config
{
public:
    int windowWidth  = 480;
    int windowHeight = 336;

    std::unordered_map<std::string, std::string> mapActionKey
        = { { "left", "a" }, { "right", "d" }, { "up", "w" }, { "down", "s" } };
};