#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include "RestaurantAudio.h"

#include <Windows.h>
#include <iostream>
#include <fstream>
#include <vector>

RestaurantAudio::RestaurantAudio()
    : engineInitialized(false),
    musicOpened(false),
    doorOpened(false),
    backgroundEnabled(false)
{
}

RestaurantAudio::~RestaurantAudio()
{
    Shutdown();
}

//  ÕÊÌ· «·„”«— ≈·Ï „”«— „ÿ·ﬁ
std::wstring RestaurantAudio::MakeAbsolutePath(
    const std::wstring& path) const
{
    if (path.empty())
        return L"";

    DWORD required = GetFullPathNameW(
        path.c_str(), 0, nullptr, nullptr
    );

    if (required == 0)
        return path;

    std::vector<wchar_t> buffer(required + 1);

    DWORD written = GetFullPathNameW(
        path.c_str(),
        static_cast<DWORD>(buffer.size()),
        buffer.data(),
        nullptr
    );

    if (written == 0 || written >= buffer.size())
        return path;

    return std::wstring(buffer.data(), written);
}

//  ÕÊÌ· «·‰’ „‰ Unicode ≈·Ï UTF-8
std::string RestaurantAudio::WideToUTF8(
    const std::wstring& text) const
{
    if (text.empty())
        return "";

    int size = WideCharToMultiByte(
        CP_UTF8,
        0,
        text.c_str(),
        -1,
        nullptr,
        0,
        nullptr,
        nullptr
    );

    if (size <= 0)
        return "";

    std::string result(size, '\0');

    WideCharToMultiByte(
        CP_UTF8,
        0,
        text.c_str(),
        -1,
        &result[0],
        size,
        nullptr,
        nullptr
    );

    result.pop_back();

    return result;
}

//  ÂÌ∆… ‰Ÿ«„ «·’Ê 
bool RestaurantAudio::Initialize(
    const std::wstring& backgroundMusicPath,
    const std::wstring& doorSoundPath)
{
    Shutdown();

    std::ofstream log("audio_debug.txt");

    log << "Initializing miniaudio...\n";

    ma_result result = ma_engine_init(
        nullptr,
        &engine
    );

    if (result != MA_SUCCESS)
    {
        log << "Engine initialization failed: "
            << ma_result_description(result) << "\n";

        std::cout << "Audio engine initialization failed.\n";

        return false;
    }

    engineInitialized = true;

    log << "Audio engine initialized successfully.\n";

    // ---------------- MUSIC ----------------

    std::wstring musicPath =
        MakeAbsolutePath(backgroundMusicPath);

    std::string musicUTF8 =
        WideToUTF8(musicPath);

    DWORD musicAttributes =
        GetFileAttributesW(musicPath.c_str());

    if (!musicPath.empty() &&
        musicAttributes != INVALID_FILE_ATTRIBUTES)
    {
        result = ma_sound_init_from_file(
            &engine,
            musicUTF8.c_str(),
            MA_SOUND_FLAG_STREAM,
            nullptr,
            nullptr,
            &music
        );

        if (result == MA_SUCCESS)
        {
            musicOpened = true;

            ma_sound_set_looping(
                &music,
                MA_TRUE
            );

            log << "Music loaded successfully.\n";
        }
        else
        {
            log << "Music loading failed: "
                << ma_result_description(result) << "\n";
        }
    }
    else
    {
        log << "Music file not found: "
            << musicUTF8 << "\n";
    }

    // ---------------- DOOR ----------------

    std::wstring doorPath =
        MakeAbsolutePath(doorSoundPath);

    std::string doorUTF8 =
        WideToUTF8(doorPath);

    DWORD doorAttributes =
        GetFileAttributesW(doorPath.c_str());

    if (!doorPath.empty() &&
        doorAttributes != INVALID_FILE_ATTRIBUTES)
    {
        result = ma_sound_init_from_file(
            &engine,
            doorUTF8.c_str(),
            0,
            nullptr,
            nullptr,
            &door
        );

        if (result == MA_SUCCESS)
        {
            doorOpened = true;

            log << "Door sound loaded successfully.\n";
        }
        else
        {
            log << "Door sound loading failed: "
                << ma_result_description(result) << "\n";
        }
    }
    else
    {
        log << "Door file not found: "
            << doorUTF8 << "\n";
    }

    //  ‘€Ì· «·„Ê”ÌﬁÏ  ·ﬁ«∆Ì« ≈–«  „  Õ„Ì·Â«
    if (musicOpened)
    {
        result = ma_sound_start(&music);

        if (result == MA_SUCCESS)
        {
            backgroundEnabled = true;
            log << "Background music started.\n";
        }
        else
        {
            log << "Music start failed.\n";
        }
    }

    log << "Music ready: " << musicOpened << "\n";
    log << "Door ready: " << doorOpened << "\n";

    return musicOpened || doorOpened;
}

//  ‘€Ì· «·„Ê”ÌﬁÏ
void RestaurantAudio::PlayBackground()
{
    if (!engineInitialized || !musicOpened)
        return;

    ma_sound_stop(&music);

    ma_sound_seek_to_pcm_frame(
        &music,
        0
    );

    if (ma_sound_start(&music) == MA_SUCCESS)
        backgroundEnabled = true;
}

// ≈Ìﬁ«› «·„Ê”ÌﬁÏ
void RestaurantAudio::StopBackground()
{
    if (musicOpened)
        ma_sound_stop(&music);

    backgroundEnabled = false;
}

//  »œÌ· Õ«·… «·„Ê”ÌﬁÏ
void RestaurantAudio::ToggleBackground()
{
    SetBackgroundEnabled(!backgroundEnabled);
}

//  ‘€Ì· √Ê ≈Ìﬁ«› «·„Ê”ÌﬁÏ
void RestaurantAudio::SetBackgroundEnabled(bool enabled)
{
    if (enabled)
        PlayBackground();
    else
        StopBackground();
}

//  ‘€Ì· ’Ê  «·»«»
void RestaurantAudio::PlayDoor()
{
    if (!engineInitialized || !doorOpened)
        return;

    ma_sound_stop(&door);

    ma_sound_seek_to_pcm_frame(
        &door,
        0
    );

    ma_sound_start(&door);
}

// ≈€·«ﬁ Ã„Ì⁄ „Ê«—œ «·’Ê 
void RestaurantAudio::Shutdown()
{
    if (musicOpened)
    {
        ma_sound_stop(&music);
        ma_sound_uninit(&music);

        musicOpened = false;
    }

    if (doorOpened)
    {
        ma_sound_stop(&door);
        ma_sound_uninit(&door);

        doorOpened = false;
    }

    if (engineInitialized)
    {
        ma_engine_uninit(&engine);
        engineInitialized = false;
    }

    backgroundEnabled = false;
}

bool RestaurantAudio::IsBackgroundEnabled() const
{
    return backgroundEnabled;
}

bool RestaurantAudio::IsReady() const
{
    return musicOpened || doorOpened;
}