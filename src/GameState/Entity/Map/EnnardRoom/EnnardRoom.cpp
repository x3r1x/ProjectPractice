//
// Created by x3r1x on 12/13/26.
//

#include "EnnardRoom.hpp"

#include "../../../Audio/GameAudio.hpp"

const std::array<MetalDoor, 3> &EnnardRoom::GetDoors() const
{
    return m_doors;
}

DoorSide EnnardRoom::GetThreatenedDoor() const
{
    return m_ennard.GetThreatenedDoor();
}

void EnnardRoom::ToggleDoor(DoorSide side, GameAudio &audio)
{
    if (side == DoorSide::NoDoor)
        return;

    auto &door = m_doors.at(static_cast<std::size_t>(side));
    door.SetIsClosed(!door.GetIsClosed());
    audio.PlayEffect(GameSound::MetalDoor);
}

void EnnardRoom::Update(float elapsedTime, GameAudio &audio)
{
    const auto side = GetThreatenedDoor();
    const bool closed = side != DoorSide::NoDoor && m_doors.at(static_cast<std::size_t>(side)).GetIsClosed();
    m_ennard.Update(elapsedTime, audio, closed);
}

bool EnnardRoom::HasEnteredRoom() const
{
    return m_ennard.GetPosition() == EnnardPosition::AT_ROOM;
}
