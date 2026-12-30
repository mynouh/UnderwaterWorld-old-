
#include "HarborAudio.h"

HarborAudio::HarborAudio()
    : engineInitialized(false),
    wavesInitialized(false)
{
}

HarborAudio::~HarborAudio()
{
    Shutdown();
}

bool HarborAudio::Initialize(const char* wavesPath)
{
    Shutdown();

    if (ma_engine_init(nullptr, &engine) != MA_SUCCESS)
    {
        return false;
    }

    engineInitialized = true;

    if (ma_sound_init_from_file(
        &engine,
        wavesPath,
        MA_SOUND_FLAG_STREAM,
        nullptr,
        nullptr,
        &waves
    ) != MA_SUCCESS)
    {
        Shutdown();
        return false;
    }

    wavesInitialized = true;

    ma_sound_set_looping(&waves, MA_TRUE);
    ma_sound_set_volume(&waves, 0.45f);

    return true;
}

void HarborAudio::PlayWaves()
{
    if (wavesInitialized)
    {
        ma_sound_start(&waves);
    }
}

void HarborAudio::StopWaves()
{
    if (wavesInitialized)
    {
        ma_sound_stop(&waves);
    }
}

void HarborAudio::SetWavesVolume(float volume)
{
    if (wavesInitialized)
    {
        if (volume < 0.0f)
            volume = 0.0f;

        if (volume > 1.0f)
            volume = 1.0f;

        ma_sound_set_volume(&waves, volume);
    }
}

void HarborAudio::Shutdown()
{
    if (wavesInitialized)
    {
        ma_sound_uninit(&waves);
        wavesInitialized = false;
    }

    if (engineInitialized)
    {
        ma_engine_uninit(&engine);
        engineInitialized = false;
    }
}

bool HarborAudio::IsReady() const
{
    return engineInitialized && wavesInitialized;
}
