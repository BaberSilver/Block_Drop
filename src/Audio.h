#pragma once

#include <array>
#include <filesystem>
#include <optional>

#include <SFML/Audio.hpp>

enum class SoundEffect { Move, Rotate, Drop, Clear, GameOver, Count };

struct MusicTrack {
    const char* name;
    const char* file;
};

inline constexpr std::array<MusicTrack, 4> MUSIC_TRACKS = {{
    {"KOROBEINIKI", "music_korobeiniki.wav"},
    {"ODE TO JOY", "music_ode.wav"},
    {"MINUET", "music_minuet.wav"},
    {"OFF", nullptr},
}};

struct Settings;

class Audio {
public:
    bool load(const std::filesystem::path& folder);
    void apply(const Settings& settings);

    void play(SoundEffect effect);
    void restartMusic();
    void resumeMusic();
    void pauseMusic();
    void stopMusic();

private:
    static constexpr std::size_t EFFECT_COUNT = static_cast<std::size_t>(SoundEffect::Count);

    std::filesystem::path folder_;
    std::array<sf::SoundBuffer, EFFECT_COUNT> buffers_;
    std::array<std::optional<sf::Sound>, EFFECT_COUNT> sounds_;
    sf::Music music_;
    int track_ = -1;
    bool hasMusic_ = false;

    void selectTrack(int track);
};
