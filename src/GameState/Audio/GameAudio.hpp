//
// Created by x3r1x on 12/10/26.
//


#pragma once

#include <map>
#include <memory>
#include <string>
#include <utility>

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/System/Vector2.hpp>

class Enemy;

enum class GameSound
{
    ClassicalDoor,
    Flashlight,
    Keys,
    Paper,
    MetalDoor,
    SpecialKey
};

class GameAudio
{
    enum class Channels { Original, RequireMono };
    std::map<std::pair<std::string, Channels>, std::unique_ptr<sf::SoundBuffer>> m_buffers;
    std::map<const Enemy *, std::unique_ptr<sf::Sound>> m_voices;

    std::unique_ptr<sf::Sound> m_directionalSound;
    std::unique_ptr<sf::Sound> m_globalVoice;
    std::map<GameSound, std::unique_ptr<sf::Sound>> m_effects;

    const sf::SoundBuffer *LoadBuffer(const std::string &path, Channels channels);

public:
    void PlayGlobalVoice(const std::string &path, float volume);
    bool HasActiveGlobalVoice() const;
    void PlayDirectionalSound(const std::string &path, float pan, float volume);
    void PlayEffect(GameSound effect);
    static void SetListenerPosition(sf::Vector2f position);
    void SetVoicePosition(const Enemy &source, sf::Vector2f position);
    bool PlayVoice(const Enemy &source, const std::string &path, sf::Vector2f position,
                   float minDistanceInTiles);
    bool HasActiveVoice(const Enemy &source) const;

    void SetPaused(bool paused) const;
    void StopVoices();
};
