#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3_mixer/SDL_mixer.h>

class AudioManager
{
    friend class ResourceManager;

    struct AudioDelete
    {
        void operator()(MIX_Audio *audio) const
        {
            if (audio) { MIX_DestroyAudio(audio); }
        }
    };

public:
    AudioManager();
    ~AudioManager();
    AudioManager(AudioManager &&) = delete;

private:
    MIX_Audio *loadSound(const std::string &file_path);
    void       unloadSound(const std::string &file_path);
    MIX_Audio *getSound(const std::string &file_path);
    void       clearSoundCache();

    MIX_Audio *loadMusic(const std::string &file_path);
    void       unloadMusic(const std::string &file_path);
    MIX_Audio *getMusic(const std::string &file_path);
    void       clearMusicCache();

    void clearCache();

    MIX_Mixer                                                               *m_mixer = nullptr;
    std::unordered_map<std::string, std::unique_ptr<MIX_Audio, AudioDelete>> m_sound_cache;
    std::unordered_map<std::string, std::unique_ptr<MIX_Audio, AudioDelete>> m_music_cache;
};