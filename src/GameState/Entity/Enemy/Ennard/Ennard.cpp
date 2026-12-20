//
// Created by x3r1x on 12/12/26.
//

#include "Ennard.hpp"

#include <iostream>
#include <string>

#include "../../../../utils.hpp"
#include "../../../Audio/GameAudio.hpp"
#include "../EnemyConstants.hpp"

EnnardMovementSound GetEnnardMovementSound(const EnnardPosition position)
{
    switch (position)
    {
    case EnnardPosition::CAM_2:      return {ENNARD_PAN_LEFT, ENNARD_VOLUME_BRANCH};
    case EnnardPosition::UNSEEN:     return {ENNARD_PAN_CENTER, ENNARD_VOLUME_BRANCH};
    case EnnardPosition::CAM_3:      return {ENNARD_PAN_RIGHT, ENNARD_VOLUME_BRANCH};
    case EnnardPosition::CAM_4_FAR:  return {ENNARD_PAN_LEFT, ENNARD_VOLUME_APPROACH};
    case EnnardPosition::CAM_5_FAR:  return {ENNARD_PAN_CENTER, ENNARD_VOLUME_APPROACH};
    case EnnardPosition::CAM_6_FAR:  return {ENNARD_PAN_RIGHT, ENNARD_VOLUME_APPROACH};
    case EnnardPosition::CAM_4_DOOR: return {ENNARD_PAN_LEFT, ENNARD_VOLUME_DOOR};
    case EnnardPosition::CAM_5_DOOR: return {ENNARD_PAN_CENTER, ENNARD_VOLUME_DOOR};
    case EnnardPosition::CAM_6_DOOR: return {ENNARD_PAN_RIGHT, ENNARD_VOLUME_DOOR};
    case EnnardPosition::AT_ROOM:    return {ENNARD_PAN_CENTER, ENNARD_VOLUME_DOOR};
    case EnnardPosition::SPAWN:
    case EnnardPosition::CAM_1:      return {ENNARD_PAN_CENTER, ENNARD_VOLUME_START};
    }
    return {};
}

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
    if (GenerateRandomNumber(0, ENNARD_MAX_AI) < m_currentAI)
        Move(audio);
}

DoorSide Ennard::GetThreatenedDoor() const
{
    switch (m_position)
    {
    case EnnardPosition::CAM_4_DOOR:
        return DoorSide::Left;
    case EnnardPosition::CAM_5_DOOR:
        return DoorSide::Front;
    case EnnardPosition::CAM_6_DOOR:
        return DoorSide::Right;
    default:
        return DoorSide::NoDoor;
    }
}

void Ennard::Move(GameAudio &audio)
{
    const auto &routes = ENNARD_MOVEMENTS.at(m_position);
    float roll = static_cast<float>(GenerateRandomNumber(0, 100)) / 100.f;
    for (const auto &movement : routes)
    {
        if (roll < movement.probability || &movement == &routes.back())
        {
            m_position = movement.to;
            std::cout << "Ennard position: " << static_cast<int>(m_position) << std::endl;
            const float soundRoll = static_cast<float>(GenerateRandomNumber(0, 100)) / 100.f;
            if (m_isAggressive || soundRoll >= ENNARD_SOUNDLESS_MOVEMENT_PROBABILITY)
                PlayMovementSound(audio);
            return;
        }
        roll -= movement.probability;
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
    constexpr auto elizabethIndex = ENNARD_ELIZABETH_FIRST_LINE - 1;
    if (!m_isAggressive && m_nextVoiceLine >= elizabethIndex)
        return;

    if (m_isAggressive && m_nextVoiceLine <= elizabethIndex && elizabethIndex < lines.size())
    {
        audio.PlayGlobalVoice(lines[elizabethIndex].path, ENNARD_VOICE_VOLUME);
        m_nextVoiceLine = elizabethIndex + 1;
        m_voiceElapsed = 0.f;
        m_isVoicePlaying = true;
        return;
    }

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

void Ennard::Update(const float elapsedTime, GameAudio &audio, bool threatenedDoorClosed)
{
    if (m_nightEnded || m_position == EnnardPosition::AT_ROOM)
    {
        return;
    }

    UpdateVoice(elapsedTime, audio);

    m_secondsBeforeMovement -= elapsedTime;

    if (m_secondsBeforeMovement > 0.f)
    {
        return;
    }

    if (GetThreatenedDoor() != DoorSide::NoDoor)
    {
        if (!threatenedDoorClosed)
        {
            m_position = EnnardPosition::AT_ROOM;
            return;
        }
        Move(audio);
    }
    else
    {
        TryMovement(audio);
    }

    m_secondsBeforeMovement = m_movementInterval;
}
