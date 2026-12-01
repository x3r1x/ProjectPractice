//
// Created by x3r1x on 12/2/26.
//

#include "EntityAnimator.hpp"

#include <algorithm>

EntityAnimator::EntityAnimator(sf::Sprite &sprite, const sf::Vector2i frameSize,
                               const sf::Vector2f scale, const float frameDuration)
    : m_sprite(sprite), m_frameSize(frameSize), m_baseScale(scale), m_frameDuration(frameDuration)
{
}

void EntityAnimator::Init(const sf::Vector2u textureSize)
{
    if (m_frameSize.x <= 0 || m_frameSize.y <= 0 ||
        m_frameSize.x * ENTITY_ATLAS_FRAMES > textureSize.x || m_frameSize.y > textureSize.y)
    {
        if (textureSize.x >= ENTITY_ATLAS_FRAMES && textureSize.y > 0)
        {
            m_frameSize = {static_cast<int>(textureSize.x / ENTITY_ATLAS_FRAMES),
                           static_cast<int>(textureSize.y)};
        }
    }

    m_currentFrame = 0;
    m_elapsedTime = 0.0f;

    ApplyFrame();
    m_sprite.setOrigin({m_frameSize.x / 2.0f, m_frameSize.y / 2.0f});
    ApplyScale();
}

void EntityAnimator::ApplyFrame() const
{
    m_sprite.setTextureRect(sf::IntRect({m_currentFrame * m_frameSize.x, 0}, m_frameSize));
}

void EntityAnimator::ApplyScale()
{
    m_sprite.setScale({m_facingRight ? m_baseScale.x : -m_baseScale.x, m_baseScale.y});
}

void EntityAnimator::Update(const bool isMoving, const float deltaTime, const float speedMultiplier)
{
    if (!isMoving)
    {
        if (m_currentFrame != 0)
        {
            m_currentFrame = 0;
            ApplyFrame();
        }
        m_elapsedTime = 0.0f;
        return;
    }

    if (m_currentFrame == 0)
    {
        m_currentFrame = 1;
        m_elapsedTime = 0.0f;
        ApplyFrame();
        return;
    }

    const float effectiveMultiplier = std::max(0.1f, speedMultiplier);
    const float currentDuration = m_frameDuration / effectiveMultiplier;

    m_elapsedTime += deltaTime;
    while (m_elapsedTime >= currentDuration)
    {
        m_elapsedTime -= currentDuration;
        m_currentFrame = m_currentFrame == 1 ? 2 : 1;
        ApplyFrame();
    }
}

void EntityAnimator::SetFacingRight(const bool facingRight)
{
    m_facingRight = facingRight;
    ApplyScale();
}

bool EntityAnimator::IsFacingRight() const
{
    return m_facingRight;
}

void EntityAnimator::SetScale(const sf::Vector2f scale)
{
    m_baseScale = scale;
    ApplyScale();
}

sf::Vector2f EntityAnimator::GetScale() const
{
    return m_baseScale;
}

void EntityAnimator::SetFrameSize(const sf::Vector2i frameSize)
{
    m_frameSize = frameSize;
    m_sprite.setOrigin({m_frameSize.x / 2.0f, m_frameSize.y / 2.0f});
    ApplyFrame();
}

sf::Vector2i EntityAnimator::GetFrameSize() const
{
    return m_frameSize;
}
