#pragma once

#include <string>
#include "miniaudio.h"

class RestaurantAudio
{
public:
    RestaurantAudio();
    ~RestaurantAudio();

    RestaurantAudio(const RestaurantAudio&) = delete;
    RestaurantAudio& operator=(const RestaurantAudio&) = delete;

    bool Initialize(
        const std::wstring& backgroundMusicPath,
        const std::wstring& doorSoundPath
    );

    void PlayBackground();
    void StopBackground();
    void ToggleBackground();
    void SetBackgroundEnabled(bool enabled);
    void PlayDoor();
    void Shutdown();

    bool IsBackgroundEnabled() const;
    bool IsReady() const;

private:
    ma_engine engine;
    ma_sound music;
    ma_sound door;

    bool engineInitialized;
    bool musicOpened;
    bool doorOpened;
    bool backgroundEnabled;

    std::wstring MakeAbsolutePath(
        const std::wstring& path
    ) const;

    std::string WideToUTF8(
        const std::wstring& text
    ) const;
};