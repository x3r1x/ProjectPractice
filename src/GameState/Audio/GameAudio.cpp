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
} // namespace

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

const sf::SoundBuffer *GameAudio::LoadBuffer(const std::string &path, const Channels channels)
{
    auto [buffer, inserted] = m_buffers.try_emplace(std::make_pair(path, channels));
    if (inserted)
    {
        auto loaded = std::make_unique<sf::SoundBuffer>();
        if (!loaded->loadFromFile(path))
        {
            std::cerr << "Could not load game sound: " << path << '\n';
        }
        else if (channels == Channels::RequireMono && loaded->getChannelCount() != 1)
        {
            std::cerr << "Sound must be mono: " << path << '\n';
        }
        else
        {
            buffer->second = std::move(loaded);
        }
    }

    return buffer->second.get();
}

void GameAudio::PlayGlobalVoice(const std::string &path, float volume)
{
    if (const auto *buffer = LoadBuffer(path, Channels::Original))
    {
        m_globalVoice = std::make_unique<sf::Sound>(*buffer);
        m_globalVoice->setSpatializationEnabled(false);
        m_globalVoice->setVolume(volume);
        m_globalVoice->play();
    }
}

bool GameAudio::HasActiveGlobalVoice() const
{
    return m_globalVoice && m_globalVoice->getStatus() != sf::Sound::Status::Stopped;
}

void GameAudio::PlayDirectionalSound(const std::string &path, const float pan, const float volume)
{
    const auto *buffer = LoadBuffer(path, Channels::RequireMono);
    if (!buffer)
    {
        return;
    }

    m_directionalSound = std::make_unique<sf::Sound>(*buffer);
    m_directionalSound->setSpatializationEnabled(false);
    m_directionalSound->setPan(pan);
    m_directionalSound->setVolume(volume);
    m_directionalSound->play();
}

void GameAudio::PlayEffect(const GameSound effect)
{
    static const std::map<GameSound, std::string> paths{
        {GameSound::ClassicalDoor, "../assets/sounds/Classical Door.mp3"},
        {GameSound::Flashlight, "../assets/sounds/Flashlight.mp3"},
        {GameSound::Keys, "../assets/sounds/Keys.mp3"},
        {GameSound::Paper, "../assets/sounds/Paper.mp3"},
        {GameSound::MetalDoor, "../assets/sounds/Metal Door.mp3"},
        {GameSound::SpecialKey, "../assets/sounds/Special Key.mp3"},
    };

    auto [sound, inserted] = m_effects.try_emplace(effect);
    if (inserted)
    {
        if (const auto *buffer = LoadBuffer(paths.at(effect), Channels::Original))
        {
            sound->second = std::make_unique<sf::Sound>(*buffer);
            sound->second->setSpatializationEnabled(false);
        }
    }

    if (sound->second)
    {
        sound->second->stop();
        sound->second->play();
    }
}

bool GameAudio::PlayVoice(const Enemy &source, const std::string &path, const sf::Vector2f position,
                          const float minDistanceInTiles)
{
    const auto *buffer = LoadBuffer(path, Channels::RequireMono);
    if (!buffer)
    {
        return false;
    }

    auto sound = std::make_unique<sf::Sound>(*buffer);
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
    const auto setPaused = [paused](sf::Sound &sound)
    {
        if (paused && sound.getStatus() == sf::Sound::Status::Playing)
        {
            sound.pause();
        }
        else if (!paused && sound.getStatus() == sf::Sound::Status::Paused)
        {
            sound.play();
        }
    };
    for (const auto &entry : m_voices)
        setPaused(*entry.second);
    if (m_directionalSound)
        setPaused(*m_directionalSound);
    if (m_globalVoice)
        setPaused(*m_globalVoice);
}

void GameAudio::StopVoices()
{
    m_voices.clear();
    m_directionalSound.reset();
    m_globalVoice.reset();
}
