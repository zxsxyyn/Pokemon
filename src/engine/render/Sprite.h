#pragma once
#include <string>
#include <optional>
#include <glm/vec2.hpp>
#include <SDL3/SDL_rect.h>

class Sprite
{
public:
    Sprite() = default;
    Sprite(
        const std::string              &texture_id,
        const std::optional<SDL_FRect> &src_rect           = std::nullopt,
        bool                            is_horizontal_flip = false)
        : texture_id(texture_id)
        , src_rect(src_rect)
        , is_horizontal_flip(is_horizontal_flip)
    {}
    std::string              texture_id;                  // 纹理ID
    std::optional<SDL_FRect> src_rect;                    // 纹理裁剪区域
    bool                     is_horizontal_flip = false;  // 是否水平翻转
};