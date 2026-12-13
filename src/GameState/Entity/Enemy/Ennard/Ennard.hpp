//
// Created by x3r1x on 12/12/26.
//

#ifndef SFML_TEST_ENNARD_HPP
#define SFML_TEST_ENNARD_HPP
#include <cstddef>
#include "../../../Interactable/MetalDoor/MetalDoor.hpp"
#include "../EnemyConstants.hpp"
#include "EnnardConfig.hpp"

class GameAudio;

class Ennard
{
    EnnardPosition m_position = EnnardPosition::SPAWN;

    int m_currentAI = ENNARD_START_AI;
    float m_secondsBeforeMovement;
    float m_movementInterval = ENNARD_BASIC_MOVEMENT_INTERVAL;
    bool m_nightEnded = false;
    bool m_isAggressive = false;

    std::size_t m_nextVoiceLine = 0;
    float m_voiceElapsed = 0.f;
    bool m_isVoicePlaying = false;

    int m_lastMovementClip = 0;

    void UpdateVoice(float elapsedTime, GameAudio &audio);
    void PlayMovementSound(GameAudio &audio);
    void Move(GameAudio &audio);
    void TryMovement(GameAudio &audio);
public:
    Ennard();

    void SetCurrentAI(int currentAI);
    void SetIsAggressive(bool isAggressive);

    EnnardPosition GetPosition() const;

    DoorSide GetThreatenedDoor() const;
    void EndNight(GameAudio &audio);
    void Update(float elapsedTime, GameAudio &audio, bool threatenedDoorClosed);

};

#endif // SFML_TEST_ENNARD_HPP
