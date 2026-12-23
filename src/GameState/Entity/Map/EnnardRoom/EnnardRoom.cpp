//
// Created by x3r1x on 12/13/26.
//

#include "EnnardRoom.hpp"

#include <algorithm>
#include <cmath>

#include "../../../Audio/GameAudio.hpp"

EnnardRoom::EnnardRoom(sf::Vector2i left, sf::Vector2i front, sf::Vector2i right,
                       sf::Vector2i monitor)
    : m_doors{{{DoorSide::Left, left}, {DoorSide::Front, front}, {DoorSide::Right, right}}},
      m_cameraStand(monitor)
{
}

std::array<MetalDoor, ENNARD_ROOM_DOORS_AMOUNT> &EnnardRoom::GetDoors()
{
    return m_doors;
}

DoorSide EnnardRoom::GetThreatenedDoor() const
{
    return m_ennard.GetThreatenedDoor();
}

CameraStand &EnnardRoom::GetCameraStand()
{
    return m_cameraStand;
}

int EnnardRoom::CountClosedDoors() const
{
    int closed = 0;
    for (const auto &door : m_doors)
        if (door.GetIsClosed())
            ++closed;
    return closed;
}

int EnnardRoom::GetUsage() const
{
    if (m_power <= 0.0)
    {
        return 0;
    }

    return 1 + CountClosedDoors() + (m_cameraStand.IsOpen() ? 1 : 0);
}

int EnnardRoom::GetPowerPercent() const
{
    return static_cast<int>(std::ceil(m_power));
}

double EnnardRoom::GetElapsedSeconds() const
{
    return m_nightElapsed;
}

bool EnnardRoom::HasNightEnded() const
{
    return m_nightElapsed >= ENNARD_NIGHT_DURATION;
}

void EnnardRoom::UpdatePower(double elapsedTime, GameAudio &audio)
{
    if (m_power <= 0.0)
        return;

    const int closed = CountClosedDoors();
    const double drain = ENNARD_BASE_DRAIN + closed * ENNARD_DOOR_DRAIN +
                         (m_cameraStand.IsOpen() ? ENNARD_MONITOR_DRAIN : 0.0);
    m_power = std::max(0.0, m_power - drain * elapsedTime);
    if (m_power == 0.0)
    {
        m_cameraStand.PowerOff();
        for (auto &door : m_doors)
        {
            door.PowerOff();
        }

        if (closed > 0)
        {
            audio.PlayEffect(GameSound::MetalDoor);
        }
    }
}

void EnnardRoom::Update(float elapsedTime, GameAudio &audio)
{
    if (HasNightEnded() || HasEnteredRoom())
    {
        return;
    }

    const double step = std::min<double>(elapsedTime, ENNARD_NIGHT_DURATION - m_nightElapsed);
    const double previous = m_nightElapsed;
    m_nightElapsed += step;
    UpdatePower(step, audio);
    if (HasNightEnded())
    {
        audio.StopVoices();
        m_ennard.EndNight(audio);
        return;
    }

    constexpr double aggressiveStart = ENNARD_NIGHT_DURATION - ENNARD_AGGRESSIVE_SECONDS_REMAINING;
    if (previous < aggressiveStart && m_nightElapsed >= aggressiveStart)
    {
        m_ennard.SetCurrentAI(ENNARD_MAX_AI);
        m_ennard.SetIsAggressive(true);
    }
    else if (previous < ENNARD_THIRD_AI_SECONDS && m_nightElapsed >= ENNARD_THIRD_AI_SECONDS)
        m_ennard.SetCurrentAI(ENNARD_THIRD_AI);
    else if (previous < ENNARD_SECOND_AI_SECONDS && m_nightElapsed >= ENNARD_SECOND_AI_SECONDS)
        m_ennard.SetCurrentAI(ENNARD_SECOND_AI);

    const auto side = GetThreatenedDoor();
    const bool closed =
        side != DoorSide::NoDoor && m_doors.at(static_cast<std::size_t>(side)).GetIsClosed();
    m_ennard.Update(elapsedTime, audio, closed);
}

bool EnnardRoom::HasEnteredRoom() const
{
    return m_ennard.GetPosition() == EnnardPosition::AT_ROOM;
}

EnnardPosition EnnardRoom::GetEnnardPosition() const
{
    return m_ennard.GetPosition();
}
