//
// Created by x3r1x on 11/17/26.
//

#ifndef SFML_TEST_ENEMY_HPP
#define SFML_TEST_ENEMY_HPP
#pragma once
#include <cstddef>

#include <SFML/System/Vector2.hpp>

#include "../../../ViewModule/EnemyView/EnemyView.hpp"
#include "../../../ViewModule/JumpScare/JumpScare.hpp"
#include "../EnemyType.hpp"
#include "../EnemyVoiceConfig.hpp"

class GameAudio;

class Enemy
{
    const EnemyVoiceConfig *m_voiceConfig = nullptr;
    std::size_t m_nextVoiceLine = 0;
    float m_voiceDelayRemaining = 0.f;
    bool m_isVoicePlaying = false;

protected:
    sf::Vector2f m_position;
    sf::Vector2f m_velocity{0.0, 0.0};
    sf::IntRect m_zone;

    float m_moveSpeed;
    bool m_useGravity = true;
    bool m_isGrounded = false;
    bool m_facingRight = true;

    EnemyView m_view;
    JumpScare m_jumpScare;

    sf::FloatRect GetZoneWorldBounds() const;
    bool IsPlayerInZone(sf::Vector2f playerPosition) const;
    virtual void UpdateBehavior(const EnemyContext &context, float deltaTime) = 0;

public:
    Enemy(EnemyType type, sf::Vector2f spawnPosition, sf::IntRect zoneTiles, const std::string &spritePath,
          sf::Vector2i frameSize, sf::Vector2f scale, const std::string &soundPath,
          std::function<void()> onJumpScareEnd, const std::string &jumpScarePath,
          sf::Vector2u windowSize, float moveSpeed, bool useGravity,
          float frameDuration);
    virtual ~Enemy() = default;

    void Update(const EnemyContext &context, float deltaTime);
    void UpdateVoice(GameAudio &audio, float deltaTime);
    void ClampToZone();
    virtual void CollideWithWall(bool hitRightWall);

    EnemyView &GetView();
    JumpScare &GetJumpScare();
    sf::FloatRect GetBounds() const;

    sf::Vector2f GetPosition() const;
    void SetPosition(sf::Vector2f position);

    sf::Vector2f GetVelocity() const;
    void SetVelocity(sf::Vector2f velocity);

    bool IsGrounded() const;
    void SetGround(bool grounded);
};

#endif // SFML_TEST_ENEMY_HPP
