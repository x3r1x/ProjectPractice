//
// Created by x3r1x on 11/17/26.
//

#ifndef SFML_TEST_ENEMYVIEW_HPP
#define SFML_TEST_ENEMYVIEW_HPP
#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "../EntityAnimator/EntityAnimator.hpp"
#include "../IDrawable.hpp"

class EnemyView : public IDrawable
{
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    EntityAnimator m_animator;

public:
    EnemyView(const std::string &texturePath, sf::Vector2i frameSize, sf::Vector2f scale,
              float frameDuration);

    void SetTint(sf::Color color);
    void SetAlpha(std::uint8_t alpha);

    sf::FloatRect GetBounds() const;
    void SetPosition(sf::Vector2f position);
    void SetFacingRight(bool facingRight);
    void SetScale(sf::Vector2f scale);
    void UpdateAnimation(bool isMoving, float deltaTime, float speedMultiplier = 1.0f);

    void Draw(sf::RenderWindow &window) override;
};

#endif // SFML_TEST_ENEMYVIEW_HPP
