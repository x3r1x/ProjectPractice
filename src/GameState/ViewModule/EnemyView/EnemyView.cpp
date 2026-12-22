//
// Created by x3r1x on 11/17/26.
//

#include "EnemyView.hpp"

#include <iostream>

EnemyView::EnemyView(const std::string &texturePath, const sf::Vector2i frameSize,
                     const sf::Vector2f scale, const float frameDuration)
    : m_sprite(m_texture), m_animator(m_sprite, frameSize, scale, frameDuration)
{
    if (!m_texture.loadFromFile(texturePath))
    {
        std::cerr << "Error loading enemy texture: " << texturePath << std::endl;
        return;
    }

    m_animator.Init(m_texture.getSize());
}

void EnemyView::SetTint(sf::Color color)
{
    color.a = m_sprite.getColor().a;
    m_sprite.setColor(color);
}

void EnemyView::SetAlpha(const std::uint8_t alpha)
{
    auto color = m_sprite.getColor();
    color.a = alpha;
    m_sprite.setColor(color);
}

sf::FloatRect EnemyView::GetBounds() const
{
    return m_sprite.getGlobalBounds();
}

void EnemyView::SetPosition(const sf::Vector2f position)
{
    m_sprite.setPosition(position);
}

void EnemyView::SetFacingRight(const bool facingRight)
{
    m_animator.SetFacingRight(facingRight);
}

void EnemyView::SetScale(const sf::Vector2f scale)
{
    m_animator.SetScale(scale);
}

void EnemyView::UpdateAnimation(const bool isMoving, const float deltaTime,
                                const float speedMultiplier)
{
    m_animator.Update(isMoving, deltaTime, speedMultiplier);
}

void EnemyView::Draw(sf::RenderWindow &window)
{
    window.draw(m_sprite);
}