
#pragma once

#include "miniaudio.h"

class HarborAudio
{
public:
    HarborAudio();
    ~HarborAudio();

    HarborAudio(const HarborAudio&) = delete;
    HarborAudio& operator=(const HarborAudio&) = delete;

    bool Initialize(const char* wavesPath);

    void PlayWaves();
    void StopWaves();
    void SetWavesVolume(float volume);

    void Shutdown();

    bool IsReady() const;

private:
    ma_engine engine;
    ma_sound waves;

    bool engineInitialized;
    bool wavesInitialized;
};
