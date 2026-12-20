//
// Created by x3r1x on 12/13/26.
//

#include "EnnardRoom.hpp"

#include "../../../Audio/GameAudio.hpp"

EnnardRoom::EnnardRoom(sf::Vector2i left, sf::Vector2i front, sf::Vector2i right, sf::Vector2i monitor)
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

EnnardPosition EnnardRoom::GetEnnardPosition() const
{
    return m_ennard.GetPosition();
}
