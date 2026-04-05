#include "AudioManager.h"
#include <spdlog/spdlog.h>

AudioManager::AudioManager()
{
    if(!MIX_Init())
    {
        spdlog::error("Failed to initialize SDL_mixer: {}", SDL_GetError());
        throw std::runtime_error("Failed to initialize SDL_mixer");
    }

    m_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if(!m_mixer)
    {
        spdlog::error("Failed to create mixer device: {}", SDL_GetError());
        MIX_Quit();
        throw std::runtime_error("Failed to create mixer device");
    }
}

AudioManager::~AudioManager()
{
    MIX_StopAllTracks(m_mixer, 0);
    clearSoundCache();
    clearMusicCache();
    MIX_Quit();
}

MIX_Audio* AudioManager::loadSound(const std::string& file_path)
{
    if (m_sound_cache.find(file_path) != m_sound_cache.end())
    {
        spdlog::warn("Sound {} is already loaded", file_path);
        return m_sound_cache[file_path].get();
    }

    MIX_Audio* sound = MIX_LoadAudio(m_mixer,file_path.c_str(),true);   //音效预解码
    if (!sound)
    {
        spdlog::error("Failed to load sound {}: {}", file_path, SDL_GetError());
        return nullptr;
    }

    m_sound_cache[file_path] = std::unique_ptr<MIX_Audio, AudioDelete>(sound, AudioDelete{});
    return sound;
}

void AudioManager::unloadSound(const std::string& file_path)
{
    m_sound_cache.erase(file_path);
}

MIX_Audio* AudioManager::getSound(const std::string& file_path)
{
    auto it = m_sound_cache.find(file_path);
    if (it != m_sound_cache.end())
    {
        return it->second.get();
    }
    return loadSound(file_path);
}

void AudioManager::clearSoundCache()
{
    m_sound_cache.clear();
}

MIX_Audio* AudioManager::loadMusic(const std::string& file_path)
{
    if (m_music_cache.find(file_path) != m_music_cache.end())
    {
        return m_music_cache[file_path].get();
    }

    MIX_Audio* music = MIX_LoadAudio(m_mixer, file_path.c_str(), false);    //音乐不预解码
    if (!music)
    {
        spdlog::error("Failed to load music {}: {}", file_path, SDL_GetError());
        return nullptr;
    }

    m_music_cache[file_path] = std::unique_ptr<MIX_Audio, AudioDelete>(music, AudioDelete{});
    return music;
}

void AudioManager::unloadMusic(const std::string& file_path)
{
    m_music_cache.erase(file_path);
}

MIX_Audio* AudioManager::getMusic(const std::string& file_path)
{
    auto it = m_music_cache.find(file_path);
    if (it != m_music_cache.end())
    {
        return it->second.get();
    }
    return loadMusic(file_path);
}

void AudioManager::clearMusicCache()
{
    m_music_cache.clear();
}

void AudioManager::clearCache()
{
    clearSoundCache();
    clearMusicCache();
}