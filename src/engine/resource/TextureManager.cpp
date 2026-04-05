#include "TextureManager.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>

TextureManager::TextureManager(SDL_Renderer* renderer)
    : m_renderer(renderer)
{
}

TextureManager::~TextureManager()
{
    clearTextureCache();
}

SDL_Texture* TextureManager::loadTexture(const std::string& file_path)
{
    if (m_texture_cache.find(file_path) != m_texture_cache.end())
    {
        spdlog::warn("Texture {} is already loaded", file_path);
        return m_texture_cache[file_path].get();
    }

    SDL_Texture* texture = IMG_LoadTexture(m_renderer, file_path.c_str());
    if (!texture)
    {
        spdlog::error("Failed to load texture {}: {}", file_path, SDL_GetError());
        return nullptr;
    }

    m_texture_cache[file_path] = std::unique_ptr<SDL_Texture, TextureDelete>(texture, TextureDelete{});
    spdlog::info("Loaded texture {}", file_path);
    return texture;
}

void TextureManager::unloadTexture(const std::string& file_path)
{
    auto it = m_texture_cache.find(file_path);
    if (it != m_texture_cache.end())
    {
        m_texture_cache.erase(it);
        spdlog::info("Unloaded texture {}", file_path);
    }
    else
    {
        spdlog::warn("Texture {} is not loaded", file_path);
    }
}

SDL_Texture* TextureManager::getTexture(const std::string& file_path)
{
    auto it = m_texture_cache.find(file_path);
    if (it != m_texture_cache.end())
    {
        return it->second.get();
    }
    spdlog::warn("Texture {} is not loaded", file_path);
    return loadTexture(file_path);
}

glm::vec2 TextureManager::getTextureSize(const std::string& file_path)
{
    SDL_Texture* texture = getTexture(file_path);
    if (texture)
    {
        float width, height;
        SDL_GetTextureSize(texture, &width, &height);
        return glm::vec2(width, height);
    }
    return glm::vec2(0.0f);
}

void TextureManager::clearTextureCache()
{
    m_texture_cache.clear();
}