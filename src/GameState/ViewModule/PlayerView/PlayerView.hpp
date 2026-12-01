//
// Created by x3r1x on 10/20/26.
//

#ifndef SFML_TEST_PLAYERVIEW_H
#define SFML_TEST_PLAYERVIEW_H
#pragma once
#include <SFML/Graphics.hpp>

#include "../EntityAnimator/EntityAnimator.hpp"
#include "../IDrawable.hpp"

class PlayerView : public IDrawable
{
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    EntityAnimator m_animator;

public:
    PlayerView(sf::Vector2i frameSize,
                        sf::Vector2f scale,
                        float frameDuration);

    sf::FloatRect GetBounds() const;
    void SetPosition(sf::Vector2f newPosition);
    void SetFacingRight(bool facingRight);
    void SetScale(sf::Vector2f scale);
    void UpdateAnimation(bool isMoving, float deltaTime, float speedMultiplier = 1.0f);
    void Draw(sf::RenderWindow &window) override;
};

#endif // SFML_TEST_PLAYERVIEW_H
