#include "FontManager.h"
#include <spdlog/spdlog.h>

FontManager::FontManager()
{
    if(!TTF_Init())
    {
        spdlog::error("Failed to initialize SDL_ttf: {}", SDL_GetError());
        throw std::runtime_error("Failed to initialize SDL_ttf");
    }
}

FontManager::~FontManager()
{
    clearCache();
    TTF_Quit();
}

TTF_Font* FontManager::loadFont(const std::string& file_path, int font_size)
{
    FontKey key = { file_path, font_size };
    if (m_font_cache.find(key) != m_font_cache.end())
    {
        spdlog::warn("Font {} with size {} is already loaded", file_path, font_size);
        return m_font_cache[key].get();
    }

    TTF_Font* font = TTF_OpenFont(file_path.c_str(), font_size);
    if (!font)
    {
        spdlog::error("Failed to load font {}: {}", file_path, SDL_GetError());
        return nullptr;
    }

    m_font_cache[key] = std::unique_ptr<TTF_Font, FontDelete>(font, FontDelete{});
    return font;
}

void FontManager::unloadFont(const std::string& file_path, int font_size)
{
    FontKey key = { file_path, font_size };
    auto it = m_font_cache.find(key);
    if (it != m_font_cache.end())
    {
        m_font_cache.erase(it);
        spdlog::info("Unloaded font {} with size {}", file_path, font_size);
    }
    else
    {
        spdlog::warn("Font {} with size {} is not loaded", file_path, font_size);
    }
}

TTF_Font* FontManager::getFont(const std::string& file_path, int font_size)
{
    FontKey key = { file_path, font_size };
    auto it = m_font_cache.find(key);
    if (it != m_font_cache.end())
    {
        return it->second.get();
    }
    return loadFont(file_path, font_size);
}

void FontManager::clearCache()
{
    m_font_cache.clear();
}
