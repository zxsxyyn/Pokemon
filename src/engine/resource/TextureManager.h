#pragma once
#include <memory>
#include <string>
#include <glm/vec2.hpp>
#include <unordered_map>
#include <SDL3/SDL_render.h>

class TextureManager
{
    friend class ResourceManager;

    struct TextureDelete
    {
        void operator()(SDL_Texture *texture) const
        {
            if (texture) { SDL_DestroyTexture(texture); }
        }
    };

private:
    SDL_Renderer                                                                *m_renderer;
    std::unordered_map<std::string, std::unique_ptr<SDL_Texture, TextureDelete>> m_texture_cache;

    SDL_Texture *loadTexture(const std::string &file_path);
    void         unloadTexture(const std::string &file_path);
    SDL_Texture *getTexture(const std::string &file_path);
    glm::vec2    getTextureSize(const std::string &file_path);
    void         clearTextureCache();

public:
    explicit TextureManager(SDL_Renderer *renderer);
    ~TextureManager();
    TextureManager(TextureManager &&) = delete;
};