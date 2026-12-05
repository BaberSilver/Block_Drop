#include "Audio.h"

#include <iostream>

#include "Settings.h"

namespace {

constexpr float FULL_VOLUME = 100.f;

constexpr const char* EFFECT_FILES[] = {"move.wav", "rotate.wav", "drop.wav", "clear.wav",
                                        "gameover.wav"};

}

bool Audio::load(const std::filesystem::path& folder) {
    folder_ = folder;
    for (std::size_t i = 0; i < EFFECT_COUNT; i++) {
        if (!buffers_[i].loadFromFile(folder / EFFECT_FILES[i])) {
            std::cout << "Error loading " << EFFECT_FILES[i] << std::endl;
            return false;
        }
        sounds_[i].emplace(buffers_[i]);
    }

    for (const MusicTrack& track : MUSIC_TRACKS) {
        if (track.file && !music_.openFromFile(folder / track.file)) {
            std::cout << "Error loading " << track.file << std::endl;
            return false;
        }
    }
    return true;
}

void Audio::apply(const Settings& settings) {
    selectTrack(settings.musicTrack);
    music_.setVolume(static_cast<float>(settings.musicVolume));
    for (auto& sound : sounds_)
        sound->setVolume(static_cast<float>(settings.effectsVolume));
    sf::Listener::setGlobalVolume(settings.isMuted ? 0.f : FULL_VOLUME);
}

void Audio::selectTrack(int track) {
    if (track == track_) return;
    track_ = track;

    const bool wasPlaying = music_.getStatus() == sf::SoundSource::Status::Playing;
    music_.stop();

    const char* file = MUSIC_TRACKS[track].file;
    hasMusic_ = file && music_.openFromFile(folder_ / file);
    if (!hasMusic_) return;

    music_.setLooping(true);
    if (wasPlaying) music_.play();
}

void Audio::play(SoundEffect effect) {
    sounds_[static_cast<std::size_t>(effect)]->play();
}

void Audio::restartMusic() {
    music_.stop();
    resumeMusic();
}

void Audio::resumeMusic() {
    if (hasMusic_ && music_.getStatus() != sf::SoundSource::Status::Playing) music_.play();
}

void Audio::pauseMusic() {
    music_.pause();
}

void Audio::stopMusic() {
    music_.stop();
}
