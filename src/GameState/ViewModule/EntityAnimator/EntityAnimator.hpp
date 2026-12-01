//
// Created by x3r1x on 12/2/26.
//

#ifndef SFML_TEST_ENTITYANIMATOR_HPP
#define SFML_TEST_ENTITYANIMATOR_HPP
#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>

constexpr int ENTITY_ATLAS_FRAMES = 3;

class EntityAnimator
{
    sf::Sprite &m_sprite;
    sf::Vector2i m_frameSize;
    sf::Vector2f m_baseScale;
    float m_frameDuration;

    int m_currentFrame = 0;
    float m_elapsedTime = 0.0f;
    bool m_facingRight = true;

    void ApplyFrame() const;
    void ApplyScale();

public:
    EntityAnimator(sf::Sprite &sprite, sf::Vector2i frameSize, sf::Vector2f scale,
                   float frameDuration);

    void Init(sf::Vector2u textureSize);
    void Update(bool isMoving, float deltaTime, float speedMultiplier = 1.0f);

    void SetFacingRight(bool facingRight);
    bool IsFacingRight() const;

    void SetScale(sf::Vector2f scale);
    sf::Vector2f GetScale() const;

    void SetFrameSize(sf::Vector2i frameSize);
    sf::Vector2i GetFrameSize() const;
};

#endif // SFML_TEST_ENTITYANIMATOR_HPP
