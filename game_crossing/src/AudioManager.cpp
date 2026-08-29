#include "AudioManager.h"
#include <algorithm>
#include <iostream>


AudioManager::AudioManager() = default;

void AudioManager::loadAssets()
{
    setBgmTrack(0);

    if (trafficNoise_.openFromFile("assets/audio/traffic.wav"))
        trafficNoise_.setLooping(true);

    if (crashBuf_.loadFromFile("assets/audio/crash.wav")) {
        crashSound_.emplace(crashBuf_);
        environmentPreviewSound_.emplace(crashBuf_);
    }
    if (catBuf_.loadFromFile("assets/audio/cat.wav")) catSound_.emplace(catBuf_);
    if (deerBuf_.loadFromFile("assets/audio/deer.wav")) deerSound_.emplace(deerBuf_);
    if (fallBuf_.loadFromFile("assets/audio/fall.wav")) {
        fallSound_.emplace(fallBuf_);
    }

    if (clickBuf_.loadFromFile("assets/audio/UI.wav")) {
        clickSound_.emplace(clickBuf_);
    }
    if (hoverBuf_.loadFromFile("assets/audio/UI.wav")) {
        hoverSound_.emplace(hoverBuf_);
    }

    applyVolumes();
}

void AudioManager::setUserVolumes(float musicPercent, float sfxPercent)
{
    userMusicVolume_ = std::clamp(musicPercent, 0.f, 100.f);
    userSfxVolume_ = std::clamp(sfxPercent, 0.f, 100.f);
    applyVolumes();
}

void AudioManager::setBaseVolume(AudioCategory category, float multiplier)
{
    baseVolumes_[index(category)] = std::clamp(multiplier, 0.f, 1.f);
    applyVolumes();
    std::cout << "[Audio Mixer] " << displayName(category) << " = "
              << static_cast<int>(baseVolumes_[index(category)] * 100.f + 0.5f) << "%\n";
    logBaseVolumes();
}

void AudioManager::adjustBaseVolume(AudioCategory category, float delta)
{
    setBaseVolume(category, baseVolume(category) + delta);
}

float AudioManager::baseVolume(AudioCategory category) const { return baseVolumes_[index(category)]; }

void AudioManager::startVehicleAmbience()
{
    if (trafficNoise_.getStatus() != sf::SoundSource::Status::Playing) trafficNoise_.play();
}

void AudioManager::pauseVehicleAmbience() { trafficNoise_.pause(); }
bool AudioManager::vehicleAmbiencePlaying() const { return trafficNoise_.getStatus() == sf::SoundSource::Status::Playing; }
void AudioManager::playAnimalSample(bool deer) { if (deer ? deerSound_ : catSound_) (deer ? deerSound_ : catSound_)->play(); }
void AudioManager::playUiCrash() { if (crashSound_) crashSound_->play(); }
void AudioManager::playUiClick() { if (clickSound_) clickSound_->play(); }
void AudioManager::playUiHover() { if (hoverSound_) hoverSound_->play(); }
void AudioManager::playFallSound()
{
    if (fallSound_) fallSound_->play();
}

void AudioManager::playPreview(AudioCategory category)
{
    switch (category) {
    case AudioCategory::Music: bgMusic_.play(); break;
    case AudioCategory::VehicleSFX: startVehicleAmbience(); break;
    case AudioCategory::AnimalSFX: playAnimalSample(); break;
    case AudioCategory::EnvironmentSFX:
        if (environmentPreviewSound_) environmentPreviewSound_->play();
        break;
    case AudioCategory::UISFX: playUiCrash(); break;
    default: break;
    }
}

const char* AudioManager::displayName(AudioCategory category)
{
    switch (category) {
    case AudioCategory::Music: return "Music";
    case AudioCategory::VehicleSFX: return "Vehicles";
    case AudioCategory::AnimalSFX: return "Animals";
    case AudioCategory::EnvironmentSFX: return "Environment";
    case AudioCategory::UISFX: return "UI";
    default: return "Unknown";
    }
}

void AudioManager::applyVolumes()
{
    bgMusic_.setVolume(userMusicVolume_ * baseVolume(AudioCategory::Music));
    trafficNoise_.setVolume(userSfxVolume_ * baseVolume(AudioCategory::VehicleSFX));
    if (catSound_) catSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::AnimalSFX));
    if (deerSound_) deerSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::AnimalSFX));
    if (crashSound_) crashSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::EnvironmentSFX));
    if (fallSound_) {
        fallSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::EnvironmentSFX));
    }
    if (environmentPreviewSound_)
        environmentPreviewSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::EnvironmentSFX));
    if (clickSound_) clickSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::UISFX));
    if (hoverSound_) hoverSound_->setVolume(userSfxVolume_ * baseVolume(AudioCategory::UISFX));
}

void AudioManager::logBaseVolumes() const
{
    std::cout << "[Audio Mixer] Base: Music=" << baseVolume(AudioCategory::Music) * 100.f
              << "% Vehicles=" << baseVolume(AudioCategory::VehicleSFX) * 100.f
              << "% Animals=" << baseVolume(AudioCategory::AnimalSFX) * 100.f
              << "% Environment=" << baseVolume(AudioCategory::EnvironmentSFX) * 100.f
              << "% UI=" << baseVolume(AudioCategory::UISFX) * 100.f << "%\n";

}

void AudioManager::setBgmTrack(std::size_t index)
{
    if (index >= bgmPlaylist_.size()) return;
    currentBgmIndex_ = index;

    bgMusic_.stop();
    if (bgMusic_.openFromFile(bgmPlaylist_[currentBgmIndex_])) {
        bgMusic_.setLooping(true);

        bgMusic_.setVolume(userMusicVolume_ * baseVolume(AudioCategory::Music));

        bgMusic_.play();
    }
}

void AudioManager::cycleBgm(int direction)
{
    int newIndex = static_cast<int>(currentBgmIndex_) + direction;

    if (newIndex >= static_cast<int>(bgmPlaylist_.size())) {
        newIndex = 0;
    }
    else if (newIndex < 0) {
        newIndex = static_cast<int>(bgmPlaylist_.size()) - 1; 
    }

    setBgmTrack(static_cast<std::size_t>(newIndex));
}