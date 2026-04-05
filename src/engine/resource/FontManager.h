#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include <functional>
#include <SDL3_ttf/SDL_ttf.h>

using FontKey = std::pair<std::string, int>;
struct FontKeyHash
{
    std::size_t operator()(const FontKey& key) const
    {
        return std::hash<std::string>()(key.first) ^ std::hash<int>()(key.second);
    }
};

class FontManager
{
    friend class ResourceManager;

    struct FontDelete
    {
        void operator()(TTF_Font* font) const
        {
            if (font)
            {
                TTF_CloseFont(font);
            }
        }
    };
public:
    FontManager();
    ~FontManager();


private:
    TTF_Font* loadFont(const std::string& file_path, int font_size);
    void unloadFont(const std::string& file_path, int font_size);
    TTF_Font* getFont(const std::string& file_path, int font_size);
    void clearCache();

    std::unordered_map<FontKey, std::unique_ptr<TTF_Font, FontDelete>, FontKeyHash> m_font_cache;
};