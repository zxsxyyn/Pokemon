#pragma once
#include <memory>
#include <string>
#include <glm/vec2.hpp>

struct SDL_Renderer;
struct MIX_Audio;
struct SDL_Texture;
struct TTF_Font;

class TextureManager;
class AudioManager;
class FontManager;

class ResourceManager
{
public:
    explicit ResourceManager(SDL_Renderer *renderer);
    ~ResourceManager();
    ResourceManager(ResourceManager &&) = delete;

    void clear();

    SDL_Texture *loadTexture(const std::string &file_path);
    void         unloadTexture(const std::string &file_path);
    SDL_Texture *getTexture(const std::string &file_path);
    glm::vec2    getTextureSize(const std::string &file_path);
    void         clearTextureCache();

    MIX_Audio *loadSound(const std::string &file_path);
    void       unloadSound(const std::string &file_path);
    MIX_Audio *getSound(const std::string &file_path);
    void       clearSoundCache();

    MIX_Audio *loadMusic(const std::string &file_path);
    void       unloadMusic(const std::string &file_path);
    MIX_Audio *getMusic(const std::string &file_path);
    void       clearMusicCache();

    TTF_Font *loadFont(const std::string &file_path, int font_size);
    void      unloadFont(const std::string &file_path, int font_size);
    TTF_Font *getFont(const std::string &file_path, int font_size);
    void      clearFontCache();

private:
    SDL_Renderer                   *m_renderer = nullptr;
    std::unique_ptr<TextureManager> m_texture_manager;
    std::unique_ptr<AudioManager>   m_audio_manager;
    std::unique_ptr<FontManager>    m_font_manager;
};