#pragma once

#include <memory>
#include <set>
#include <string>

struct ma_engine;
struct ma_sound;

class Audio
{
public:
    Audio();
    ~Audio();

    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    void playSound(const std::string& fileName);
    void playMusic(const std::string& fileName);
    void toggleMute();
    bool isMuted() const { return muted; }

private:
    std::unique_ptr<ma_engine> engine;
    std::unique_ptr<ma_sound> music;
    bool engineReady = false;
    bool musicLoaded = false;
    bool muted = false;
    std::set<std::string> reportedMissing;

    std::string audioPath(const std::string& fileName) const;
    void reportMissing(const std::string& fileName);
};
