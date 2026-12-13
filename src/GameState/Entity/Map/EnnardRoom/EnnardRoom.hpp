//
// Created by x3r1x on 12/13/26.
//

#ifndef SFML_TEST_ENNARDROOM_HPP
#define SFML_TEST_ENNARDROOM_HPP
#include <array>

#include "../../../GameConstants.hpp"
#include "../../../Interactable/MetalDoor/MetalDoor.hpp"
#include "../../Enemy/Ennard/Ennard.hpp"

class EnnardRoom
{
    Ennard m_ennard;

    std::array<MetalDoor, ENNARD_ROOM_DOORS_AMOUNT> m_doors{DoorSide::Left, DoorSide::Front, DoorSide::Right};

public:
    const std::array<MetalDoor, ENNARD_ROOM_DOORS_AMOUNT> &GetDoors() const;
    DoorSide GetThreatenedDoor() const;
    void ToggleDoor(DoorSide side, GameAudio &audio);
    void Update(float elapsedTime, GameAudio &audio);
    bool HasEnteredRoom() const;
};

#endif // SFML_TEST_ENNARDROOM_HPP
