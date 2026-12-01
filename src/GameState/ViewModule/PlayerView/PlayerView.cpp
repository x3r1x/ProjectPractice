//
// Created by x3r1x on 10/20/26.
//

#include "PlayerView.hpp"

#include <iostream>

#include "../../GameConstants.hpp"

constexpr auto PATH_TO_SPRITE = "../assets/png/Nightguard.png";

PlayerView::PlayerView(const sf::Vector2i frameSize, const sf::Vector2f scale,
                       const float frameDuration)
    : m_sprite(m_texture), m_animator(m_sprite, frameSize, scale, frameDuration)
{
    if (!m_texture.loadFromFile(PATH_TO_SPRITE))
    {
        std::cerr << "Could not load Nightguard.png" << std::endl;
        return;
    }

    m_animator.Init(m_texture.getSize());
}

sf::FloatRect PlayerView::GetBounds() const
{
    return m_sprite.getGlobalBounds();
}

void PlayerView::SetPosition(const sf::Vector2f newPosition)
{
    m_sprite.setPosition(newPosition);
}

void PlayerView::SetFacingRight(const bool facingRight)
{
    m_animator.SetFacingRight(facingRight);
}

void PlayerView::SetScale(const sf::Vector2f scale)
{
    m_animator.SetScale(scale);
}

void PlayerView::UpdateAnimation(const bool isMoving, const float deltaTime,
                                 const float speedMultiplier)
{
    m_animator.Update(isMoving, deltaTime, speedMultiplier);
}

void PlayerView::Draw(sf::RenderWindow &window)
{
    window.draw(m_sprite);
}