#include "Renderer.h"
#include "Sprite.h"
#include "Camera.h"
#include "engine/resource/ResourceManager.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>

Renderer::Renderer(SDL_Renderer *renderer, ResourceManager *resource_manager)
    : renderer__(renderer)
    , m_resourceManager(resource_manager)
{}

void Renderer::drawSpirit(const Sprite &Sprite, const glm::vec2 &world_position, const glm::vec2 &scale, double angle)
{
    SDL_Texture *texture = m_resourceManager->getTexture(Sprite.texture_id);
    if (!texture) {
        spdlog::error("Failed to load texture with ID: {}", Sprite.texture_id);
        return;
    }

    // 获取纹理尺寸
    SDL_FRect src_rect = getSpiritSourceRect(Sprite);

    // 计算目标矩形
    SDL_FRect dst_rect;
    dst_rect.w = src_rect.w * scale.x;
    dst_rect.h = src_rect.h * scale.y;
    dst_rect.x = world_position.x;
    dst_rect.y = world_position.y;

    // 绘制纹理
    SDL_RenderTextureRotated(
        renderer__,
        texture,
        &src_rect,
        &dst_rect,
        angle,
        nullptr,
        Sprite.is_horizontal_flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void Renderer::drawSpiritInView(
    const Sprite &Sprite, const Camera &camera, const glm::vec2 &world_position, const glm::vec2 &scale, double angle)
{
    SDL_Texture *texture = m_resourceManager->getTexture(Sprite.texture_id);
    if (!texture) {
        spdlog::error("Failed to load texture with ID: {}", Sprite.texture_id);
        return;
    }

    // 获取纹理尺寸
    SDL_FRect src_rect = getSpiritSourceRect(Sprite);

    // 计算目标矩形
    SDL_FRect dst_rect;
    dst_rect.w = src_rect.w * scale.x;
    dst_rect.h = src_rect.h * scale.y;
    dst_rect.x = std::floor(world_position.x - camera.getPosition().x);
    dst_rect.y = std::floor(world_position.y - camera.getPosition().y);

    // 判断是否在视口内
    if (!isSpiritInView(camera, dst_rect)) {
        return;  // 不在视口内，跳过绘制
    }

    // 绘制纹理
    SDL_RenderTextureRotated(
        renderer__,
        texture,
        &src_rect,
        &dst_rect,
        angle,
        nullptr,
        Sprite.is_horizontal_flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void Renderer::drawUISprite(
    const Sprite &Sprite, const glm::vec2 &screen_position, const std::optional<glm::vec2> &size)
{
    SDL_Texture *texture = m_resourceManager->getTexture(Sprite.texture_id);
    if (!texture) {
        spdlog::error("Failed to load texture with ID: {}", Sprite.texture_id);
        return;
    }

    // 获取纹理尺寸
    SDL_FRect src_rect = getSpiritSourceRect(Sprite);

    // 计算目标矩形
    SDL_FRect dst_rect;
    dst_rect.w = size.has_value() ? size->x : src_rect.w;
    dst_rect.h = size.has_value() ? size->y : src_rect.h;
    dst_rect.x = screen_position.x;
    dst_rect.y = screen_position.y;

    // 绘制纹理
    SDL_RenderTexture(renderer__, texture, nullptr, &dst_rect);
}

void Renderer::present() { SDL_RenderPresent(renderer__); }

void Renderer::clearScreen() { SDL_RenderClear(renderer__); }

void Renderer::setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) { SDL_SetRenderDrawColor(renderer__, r, g, b, a); }

SDL_FRect Renderer::getSpiritSourceRect(const Sprite &Sprite)
{
    if (Sprite.src_rect.has_value()) { return Sprite.src_rect.value(); }
    else {
        SDL_Texture *texture = m_resourceManager->getTexture(Sprite.texture_id);
        float        tex_w, tex_h;
        SDL_GetTextureSize(texture, &tex_w, &tex_h);
        return { 0.0f, 0.0f, tex_w, tex_h };
    }
}

bool Renderer::isSpiritInView(const Camera &camera, const SDL_FRect &sprite_rect)
{
    glm::vec2 view_port_size = camera.getViewPort().size;
    return sprite_rect.x + sprite_rect.w >= 0 && sprite_rect.x <= view_port_size.x && sprite_rect.y + sprite_rect.h >= 0
           && sprite_rect.y <= view_port_size.y;
}

void Renderer::drawText(const std::string &_T, std::string const &_F, int _S, SDL_Color _C, glm::vec2 _P)
{
    auto f  = m_resourceManager->getFont(_F, _S);
    auto sf = TTF_RenderText_Solid(f, _T.c_str(), 0, _C);
    if (sf) {
        auto t = SDL_CreateTextureFromSurface(renderer__, sf);
        SDL_DestroySurface(sf);
        float texW, texH;
        SDL_GetTextureSize(t, &texW, &texH);

        SDL_FRect dstRect = { _P.x, _P.y, texW, texH };
        SDL_RenderTexture(renderer__, t, nullptr, &dstRect);
        SDL_DestroyTexture(t);
    }
}