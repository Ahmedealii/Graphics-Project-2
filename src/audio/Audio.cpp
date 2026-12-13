#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

#include "audio/Audio.h"
#include "core/Paths.h"

#include <iostream>

Audio::Audio()
    : engine(std::make_unique<ma_engine>()),
      music(std::make_unique<ma_sound>())
{
    engineReady = ma_engine_init(nullptr, engine.get()) == MA_SUCCESS;
    if (!engineReady)
        std::cerr << "No audio device found, the game will run without sound\n";
}

Audio::~Audio()
{
    if (musicLoaded)
        ma_sound_uninit(music.get());
    if (engineReady)
        ma_engine_uninit(engine.get());
}

std::string Audio::audioPath(const std::string& fileName) const
{
    return projectPath("assets/audio/" + fileName);
}

void Audio::reportMissing(const std::string& fileName)
{
    if (reportedMissing.insert(fileName).second)
        std::cerr << "Missing sound file: assets/audio/" << fileName << "\n";
}

void Audio::playSound(const std::string& fileName)
{
    if (!engineReady)
        return;
    if (ma_engine_play_sound(engine.get(), audioPath(fileName).c_str(), nullptr) != MA_SUCCESS)
        reportMissing(fileName);
}

void Audio::playMusic(const std::string& fileName)
{
    if (!engineReady)
        return;
    if (musicLoaded)
    {
        ma_sound_uninit(music.get());
        musicLoaded = false;
    }

    if (ma_sound_init_from_file(engine.get(), audioPath(fileName).c_str(), MA_SOUND_FLAG_STREAM, nullptr, nullptr, music.get()) != MA_SUCCESS)
    {
        reportMissing(fileName);
        return;
    }
    musicLoaded = true;
    ma_sound_set_looping(music.get(), MA_TRUE);
    ma_sound_start(music.get());
}

void Audio::toggleMute()
{
    muted = !muted;
    if (engineReady)
    {
        if (muted)
            ma_engine_set_volume(engine.get(), 0.0f);
        else
            ma_engine_set_volume(engine.get(), 1.0f);
    }
}
