#pragma once

#include <optional>
#include "Component.h"
#include "engine/render/Sprite.h"
#include "engine/render/Renderable.h"

class TransformComponent;

class SpriteComponent : public Component, public Renderable
{
    TransformComponent *trans__  = nullptr;
    glm::vec2           offset__ = glm::vec2(0, 0);  // 渲染时相对于transform的位置偏移
    Sprite              sprite__;
    bool                isVisible__ = true;

public:
    SpriteComponent(
        std::string const       &_Texture,
        std::optional<SDL_FRect> _SrcRect = std::nullopt,
        glm::vec2                _Offset  = glm::vec2(0, 0));
    SpriteComponent(SpriteComponent &&) = delete;
    ~SpriteComponent();

    void      setSourceRect(SDL_FRect const &_SrcRect) { sprite__.src_rect = _SrcRect; }
    void      setOffset(glm::vec2 const &_Offset) { offset__ = _Offset; }
    void      setVisible(bool _Flag) { isVisible__ = _Flag; }
    bool      isVisible() const { return isVisible__; }
    glm::vec2 position() const;

    void init() override;
    void render() override;
    void update(float) override {}
    void cleanup() override;

    // 渲染排序比较函数，按照y坐标排序
    bool operator<(const Renderable &other) const override;
};