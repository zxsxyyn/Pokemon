#include "ResourceManager.h"
#include "FontManager.h"
#include "TextureManager.h"
#include "AudioManager.h"

ResourceManager::ResourceManager(SDL_Renderer* renderer)
    : m_renderer(renderer)
{
    m_texture_manager = std::make_unique<TextureManager>(renderer);
    m_audio_manager = std::make_unique<AudioManager>();
    m_font_manager = std::make_unique<FontManager>();
}

ResourceManager::~ResourceManager()
{
    clear();
}

void ResourceManager::clear()
{
    clearTextureCache();
    clearSoundCache();
    clearMusicCache();
    clearFontCache();
}

SDL_Texture* ResourceManager::loadTexture(const std::string& file_path)
{
    return m_texture_manager->loadTexture(file_path);
}

void ResourceManager::unloadTexture(const std::string& file_path)
{
    m_texture_manager->unloadTexture(file_path);
}

SDL_Texture* ResourceManager::getTexture(const std::string& file_path)
{
    return m_texture_manager->getTexture(file_path);
}

glm::vec2 ResourceManager::getTextureSize(const std::string& file_path)
{
    return m_texture_manager->getTextureSize(file_path);
}

void ResourceManager::clearTextureCache()
{
    m_texture_manager->clearTextureCache();
}

MIX_Audio* ResourceManager::loadSound(const std::string& file_path)
{
    return m_audio_manager->loadSound(file_path);
}

void ResourceManager::unloadSound(const std::string& file_path)
{
    m_audio_manager->unloadSound(file_path);
}

MIX_Audio* ResourceManager::getSound(const std::string& file_path)
{
    return m_audio_manager->getSound(file_path);
}

void ResourceManager::clearSoundCache()
{
    m_audio_manager->clearSoundCache();
}

MIX_Audio* ResourceManager::loadMusic(const std::string& file_path)
{
    return m_audio_manager->loadMusic(file_path);
}

void ResourceManager::unloadMusic(const std::string& file_path)
{
    m_audio_manager->unloadMusic(file_path);
}

MIX_Audio* ResourceManager::getMusic(const std::string& file_path)
{
    return m_audio_manager->getMusic(file_path);
}

void ResourceManager::clearMusicCache()
{
    m_audio_manager->clearMusicCache();
}

TTF_Font* ResourceManager::loadFont(const std::string& file_path, int font_size)
{
    return m_font_manager->loadFont(file_path, font_size);
}

void ResourceManager::unloadFont(const std::string& file_path, int font_size)
{
    m_font_manager->unloadFont(file_path, font_size);
}

TTF_Font* ResourceManager::getFont(const std::string& file_path, int font_size)
{
    return m_font_manager->getFont(file_path, font_size);
}

void ResourceManager::clearFontCache()
{
    m_font_manager->clearCache();
}

