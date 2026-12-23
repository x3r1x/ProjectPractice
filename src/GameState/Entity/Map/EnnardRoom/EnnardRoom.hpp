//
// Created by x3r1x on 12/13/26.
//

#ifndef SFML_TEST_ENNARDROOM_HPP
#define SFML_TEST_ENNARDROOM_HPP
#include <array>

#include "../../../GameConstants.hpp"
#include "../../../Interactable/CameraStand/CameraStand.hpp"
#include "../../../Interactable/MetalDoor/MetalDoor.hpp"
#include "../../Enemy/Ennard/Ennard.hpp"

class EnnardRoom
{
    Ennard m_ennard;

    std::array<MetalDoor, ENNARD_ROOM_DOORS_AMOUNT> m_doors;
    CameraStand m_cameraStand;
    double m_nightElapsed = 0.0;
    double m_power = ENNARD_INITIAL_POWER;

    int CountClosedDoors() const;
    void UpdatePower(double elapsedTime, GameAudio &audio);

public:
    EnnardRoom(sf::Vector2i left, sf::Vector2i front, sf::Vector2i right, sf::Vector2i monitor);

    std::array<MetalDoor, ENNARD_ROOM_DOORS_AMOUNT> &GetDoors();
    CameraStand &GetCameraStand();
    EnnardPosition GetEnnardPosition() const;
    DoorSide GetThreatenedDoor() const;
    
    void Update(float elapsedTime, GameAudio &audio);
    
    bool HasEnteredRoom() const;
    bool HasNightEnded() const;
    
    double GetElapsedSeconds() const;
    int GetPowerPercent() const;
    int GetUsage() const;
};

#endif // SFML_TEST_ENNARDROOM_HPP
