#pragma once

#include <SDL3/SDL_rect.h>
#include <optional>
#include "Component.h"
#include "engine/render/Sprite.h"

class TransformComponent;

class SpriteComponent : public Component
{
    TransformComponent *trans__ = nullptr;
    Sprite              sprite__;
    bool                isVisible__ = true;

public:
    SpriteComponent(std::string const &_Texture, std::optional<SDL_FRect> _SrcRect = std::nullopt);
    SpriteComponent(SpriteComponent &&) = delete;
    ~SpriteComponent();

    void      setSourceRect(SDL_FRect const &_SrcRect) { sprite__.src_rect = _SrcRect; }
    void      setVisible(bool _Flag) { isVisible__ = _Flag; }
    bool      isVisible() const { return isVisible__; }
    glm::vec2 position() const;

    void init() override;
    void render() override;
    void update(float) override {}
    void cleanup() override;
};