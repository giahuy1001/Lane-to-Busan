#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <optional>
#include <vector>

enum class AudioCategory : std::size_t
{
    Music,
    VehicleSFX,
    AnimalSFX,
    EnvironmentSFX,
    UISFX,
    Count
};

class AudioManager
{
public:
    AudioManager();

    void loadAssets();
    void setUserVolumes(float musicPercent, float sfxPercent);
    void setBaseVolume(AudioCategory category, float multiplier);
    void adjustBaseVolume(AudioCategory category, float delta);
    float baseVolume(AudioCategory category) const;

    // --- Playlist Management ---
    void setBgmTrack(std::size_t index);
    void cycleBgm(int direction); 

    void startVehicleAmbience();
    void pauseVehicleAmbience();
    bool vehicleAmbiencePlaying() const;
    void playAnimalSample(bool deer = false);
    void playUiCrash();
    void playPreview(AudioCategory category);
    void playUiClick();
    void playUiHover();
    void playFallSound();

    static const char* displayName(AudioCategory category);

private:
    static constexpr std::size_t index(AudioCategory category)
    {
        return static_cast<std::size_t>(category);
    }

    static constexpr std::array<float, static_cast<std::size_t>(AudioCategory::Count)>
        kDefaultBaseVolumes = { 1.00f, 0.5f, 0.15f, 0.50f, 0.20f }; 

    void applyVolumes();
    void logBaseVolumes() const;

    float userMusicVolume_ = 100.f;
    float userSfxVolume_ = 100.f;
    std::array<float, static_cast<std::size_t>(AudioCategory::Count)> baseVolumes_
        = kDefaultBaseVolumes;

    sf::Music bgMusic_;
    sf::Music trafficNoise_;
    sf::SoundBuffer crashBuf_, catBuf_, deerBuf_;
    std::optional<sf::Sound> crashSound_, catSound_, deerSound_;
    sf::SoundBuffer clickBuf_, hoverBuf_;
    std::optional<sf::Sound> clickSound_, hoverSound_;
    sf::SoundBuffer fallBuf_;
    std::optional<sf::Sound> fallSound_;

    std::optional<sf::Sound> environmentPreviewSound_;

    // --- BGM Tracker ---
    std::size_t currentBgmIndex_ = 0;

    // Define playlist here! Make sure these files exist in folder.
    const std::vector<std::string> bgmPlaylist_ = {
        "assets/audio/Seasons (guitar cover).wav",   
        "assets/audio/Relaxed Scene.wav",            
        "assets/audio/nawhij.wav"                   
    };
};
