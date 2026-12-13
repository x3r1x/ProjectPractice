//
// Created by x3r1x on 12/13/26.
//

#ifndef SFML_TEST_ENNARDPARAMETERS_HPP
#define SFML_TEST_ENNARDPARAMETERS_HPP
#include <cstdint>
#include <map>
#include <vector>

#include "../EnemyConstants.hpp"

enum class EnnardPosition : uint8_t
{
    SPAWN = 0,

    CAM_1 = 1,

    // left path
    CAM_2 = 2,
    CAM_4_FAR = 5,
    CAM_4_DOOR = 8,

    // front path
    UNSEEN = 3,
    CAM_5_FAR = 6,
    CAM_5_DOOR = 9,

    // right path
    CAM_3 = 4,
    CAM_6_FAR = 7,
    CAM_6_DOOR = 10,

    AT_ROOM = 99
};

struct EnnardMovementSound
{
    float pan;
    float volume;
};

EnnardMovementSound GetEnnardMovementSound(EnnardPosition position);

struct EnnardMovement
{
    EnnardPosition to;
    float probability;
};

namespace EnnardMovements
{
const std::vector<EnnardMovement> ENNARD_SPAWN_MOVEMENTS = {{EnnardPosition::CAM_1, 1}};
const std::vector<EnnardMovement> ENNARD_CAM_1_MOVEMENTS = {
    {EnnardPosition::CAM_2, 0.33}, {EnnardPosition::UNSEEN, 0.34}, {EnnardPosition::CAM_3, 0.33}};

const std::vector<EnnardMovement> ENNARD_CAM_2_MOVEMENTS = {{EnnardPosition::CAM_4_FAR, 0.7},
                                                            {EnnardPosition::CAM_1, 0.3}};
const std::vector<EnnardMovement> ENNARD_CAM_4_FAR_MOVEMENTS = {{EnnardPosition::CAM_4_DOOR, 1}};
const std::vector<EnnardMovement> ENNARD_CAM_4_DOOR_MOVEMENTS = {
    {EnnardPosition::CAM_1, 0.7}, {EnnardPosition::UNSEEN, 0.15}, {EnnardPosition::CAM_3, 0.15}};

const std::vector<EnnardMovement> ENNARD_UNSEEN_MOVEMENTS = {{EnnardPosition::CAM_5_FAR, 0.7},
                                                             {EnnardPosition::CAM_1, 0.3}};
const std::vector<EnnardMovement> ENNARD_CAM_5_FAR_MOVEMENTS = {{EnnardPosition::CAM_5_DOOR, 1}};
const std::vector<EnnardMovement> ENNARD_CAM_5_DOOR_MOVEMENTS = {
    {EnnardPosition::CAM_1, 0.7}, {EnnardPosition::CAM_2, 0.15}, {EnnardPosition::CAM_3, 0.15}};

const std::vector<EnnardMovement> ENNARD_CAM_3_MOVEMENTS = {{EnnardPosition::CAM_6_FAR, 0.7},
                                                            {EnnardPosition::CAM_1, 0.3}};
const std::vector<EnnardMovement> ENNARD_CAM_6_FAR_MOVEMENTS = {{EnnardPosition::CAM_6_DOOR, 1}};
const std::vector<EnnardMovement> ENNARD_CAM_6_DOOR_MOVEMENTS = {
    {EnnardPosition::CAM_1, 0.7}, {EnnardPosition::CAM_2, 0.15}, {EnnardPosition::UNSEEN, 0.15}};

} // namespace

const std::map<EnnardPosition, std::vector<EnnardMovement>> ENNARD_MOVEMENTS = {
    {EnnardPosition::SPAWN, EnnardMovements::ENNARD_SPAWN_MOVEMENTS},
    {EnnardPosition::CAM_1, EnnardMovements::ENNARD_CAM_1_MOVEMENTS},
    {EnnardPosition::CAM_2, EnnardMovements::ENNARD_CAM_2_MOVEMENTS},
    {EnnardPosition::UNSEEN, EnnardMovements::ENNARD_UNSEEN_MOVEMENTS},
    {EnnardPosition::CAM_3, EnnardMovements::ENNARD_CAM_3_MOVEMENTS},
    {EnnardPosition::CAM_4_FAR, EnnardMovements::ENNARD_CAM_4_FAR_MOVEMENTS},
    {EnnardPosition::CAM_4_DOOR, EnnardMovements::ENNARD_CAM_4_DOOR_MOVEMENTS},
    {EnnardPosition::CAM_5_FAR, EnnardMovements::ENNARD_CAM_5_FAR_MOVEMENTS},
    {EnnardPosition::CAM_5_DOOR, EnnardMovements::ENNARD_CAM_5_DOOR_MOVEMENTS},
    {EnnardPosition::CAM_6_FAR, EnnardMovements::ENNARD_CAM_6_FAR_MOVEMENTS},
    {EnnardPosition::CAM_6_DOOR, EnnardMovements::ENNARD_CAM_6_DOOR_MOVEMENTS}};


#endif // SFML_TEST_ENNARDPARAMETERS_HPP
