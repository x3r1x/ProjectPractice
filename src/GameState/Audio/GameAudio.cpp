//
// Created by x3r1x on 12/10/26.
//


#include "GameAudio.hpp"

#include <iostream>

#include <SFML/Audio/Listener.hpp>

#include "../GameConstants.hpp"

namespace
{
constexpr float ENEMY_VOICE_ATTENUATION = 5.f;

sf::Vector3f ToAudioPosition(const sf::Vector2f position)
{
    return {position.x / TILE_SIZE, 0.f, position.y / TILE_SIZE};
}
}

void GameAudio::SetListenerPosition(const sf::Vector2f position)
{
    sf::Listener::setPosition(ToAudioPosition(position));
}

void GameAudio::SetVoicePosition(const Enemy &source, const sf::Vector2f position)
{
    if (const auto voice = m_voices.find(&source); voice != m_voices.end())
    {
        voice->second->setPosition(ToAudioPosition(position));
    }
}

bool GameAudio::PlayVoice(const Enemy &source, const std::string &path,
                          const sf::Vector2f position, const float minDistanceInTiles)
{
    auto [buffer, inserted] = m_buffers.try_emplace(path);
    if (inserted)
    {
        auto loaded = std::make_unique<sf::SoundBuffer>();
        if (!loaded->loadFromFile(path))
        {
            std::cerr << "Could not load enemy voice line: " << path << '\n';
        }
        else if (loaded->getChannelCount() != 1)
        {
            std::cerr << "Enemy voice line must be mono: " << path << '\n';
        }
        else
        {
            buffer->second = std::move(loaded);
        }
    }

    if (!buffer->second)
    {
        return false;
    }

    auto sound = std::make_unique<sf::Sound>(*buffer->second);
    sound->setPosition(ToAudioPosition(position));
    sound->setMinDistance(minDistanceInTiles);
    sound->setAttenuation(ENEMY_VOICE_ATTENUATION);
    auto &voice = m_voices[&source];
    voice = std::move(sound);
    voice->play();
    return voice->getStatus() != sf::Sound::Status::Stopped;
}

bool GameAudio::HasActiveVoice(const Enemy &source) const
{
    const auto voice = m_voices.find(&source);
    return voice != m_voices.end() && voice->second->getStatus() != sf::Sound::Status::Stopped;
}

void GameAudio::SetPaused(const bool paused) const
{
    for (const auto &entry : m_voices)
    {
        auto &sound = *entry.second;
        if (paused && sound.getStatus() == sf::Sound::Status::Playing)
        {
            sound.pause();
        }
        else if (!paused && sound.getStatus() == sf::Sound::Status::Paused)
        {
            sound.play();
        }
    }
}

void GameAudio::StopVoices()
{
    m_voices.clear();
}
