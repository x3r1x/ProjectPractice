//
// Created by x3r1x on 12/12/26.
//

#include "Ennard.hpp"

#include <iostream>
#include <string>

#include "../../../../utils.hpp"
#include "../../../Audio/GameAudio.hpp"
#include "../EnemyConstants.hpp"

Ennard::Ennard()
{
    m_secondsBeforeMovement = m_movementInterval;
}

void Ennard::PlayMovementSound(GameAudio &audio)
{
    constexpr int clipCount = ENNARD_MOVEMENT_CLIP_COUNT;
    int clip = GenerateRandomNumber(1, m_lastMovementClip ? clipCount : clipCount + 1);
    if (m_lastMovementClip && clip >= m_lastMovementClip)
    {
        ++clip;
    }

    const std::string path = std::string(ENNARD_MOVEMENT_FOLDER) + (clip < 10 ? "0" : "") +
                             std::to_string(clip) + ".mp3";
    const auto settings = GetEnnardMovementSound(m_position);
    audio.PlayDirectionalSound(path, settings.pan, settings.volume);
    m_lastMovementClip = clip;
}

void Ennard::TryMovement(GameAudio &audio)
{
    const int randomNumber = GenerateRandomNumber(0, ENNARD_MAX_AI);

    if (randomNumber < m_currentAI)
    {
        float randomPercentProbability = static_cast<float>(GenerateRandomNumber(0, 100)) / 100;

        for (const auto &movement : ENNARD_MOVEMENTS.at(m_position))
        {
            if (randomPercentProbability < movement.probability)
            {
                m_position = movement.to;
                std::cout << "Ennard position: " << static_cast<int>(movement.to) << std::endl;

                const float randomProbability = static_cast<float>(GenerateRandomNumber(0, 101)) / 100;
                if (!(randomProbability < ENNARD_SOUNDLESS_MOVEMENT_PROBABILITY && !m_isAggressive))
                {
                    PlayMovementSound(audio);
                }

                return;
            }

            randomPercentProbability -= movement.probability;
        }
    }
}

void Ennard::SetCurrentAI(const int currentAI)
{
    m_currentAI = currentAI;
}

void Ennard::SetIsAggressive(const bool isAggressive)
{
    m_isAggressive = isAggressive;

    if (m_isAggressive)
    {
        m_movementInterval = ENNARD_AGGRESSIVE_MOVEMENT_INTERVAL;
    }
    else
    {
        m_movementInterval = ENNARD_BASIC_MOVEMENT_INTERVAL;
    }
}

EnnardPosition Ennard::GetPosition() const
{
    return m_position;
}

void Ennard::UpdateVoice(float elapsedTime, GameAudio &audio)
{
    const auto &lines = ENEMY_VOICE_CONFIGS.at(EnemyType::Ennard).lines;
    if (m_nextVoiceLine >= lines.size() || audio.HasActiveGlobalVoice())
        return;

    if (m_isVoicePlaying)
    {
        m_isVoicePlaying = false;
        elapsedTime = 0.f;
    }

    const auto &line = lines[m_nextVoiceLine];
    m_voiceElapsed += elapsedTime;
    if (m_voiceElapsed < line.delayBeforeSeconds)
        return;

    audio.PlayGlobalVoice(line.path, ENNARD_VOICE_VOLUME);
    m_isVoicePlaying = true;
    m_voiceElapsed = 0.f;
    ++m_nextVoiceLine;
}

void Ennard::EndNight(GameAudio &audio)
{
    if (m_nightEnded)
        return;

    m_nightEnded = true;
    audio.PlayGlobalVoice(ENNARD_END_VOICE_PATH, ENNARD_VOICE_VOLUME);
}

void Ennard::Update(const float elapsedTime, GameAudio &audio)
{
    if (m_nightEnded)
        return;

    UpdateVoice(elapsedTime, audio);

    m_secondsBeforeMovement -= elapsedTime;

    if (m_secondsBeforeMovement <= 0)
    {
        TryMovement(audio);
        m_secondsBeforeMovement = m_movementInterval;
    }
}