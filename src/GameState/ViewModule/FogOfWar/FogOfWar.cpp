//
// Created by gleb.ryzhov on 11/28/26.
//

#include "FogOfWar.hpp"

#include <cmath>
#include <algorithm>

FogOfWar::FogOfWar(const sf::Vector2u windowSize, const float visionRadius,
                   const float transparentRadius)
    : m_lightMap(windowSize)
{
    m_visionRadius = visionRadius;
    m_transparentRadius = transparentRadius;
}

void FogOfWar::Update(const sf::Vector2f playerPosition, const Map &map)
{
    m_playerPos = playerPosition;
}

void FogOfWar::DrawRadialLight(const sf::Vector2f center, const float radius, const float transparentRadius)
{
    const float innerRadius = radius - transparentRadius;

    sf::VertexArray innerCircle(sf::PrimitiveType::TriangleFan, FOG_CIRCLE_SEGMENTS + 2);
    innerCircle[0].position = center;
    innerCircle[0].color = sf::Color::White;

    sf::VertexArray outerTor(sf::PrimitiveType::TriangleStrip, (FOG_CIRCLE_SEGMENTS + 1) * 2);

    constexpr float TWO_PI = 2 * 3.1415926535f;

    for (int i = 0; i <= FOG_CIRCLE_SEGMENTS; ++i)
    {
        const float angle = static_cast<float>(i) / FOG_CIRCLE_SEGMENTS * TWO_PI;
        const sf::Vector2f dir{std::cos(angle), std::sin(angle)};

        const sf::Vector2f innerPt = center + dir * innerRadius;
        const sf::Vector2f outerPt = center + dir * radius;

        innerCircle[i + 1].position = innerPt;
        innerCircle[i + 1].color = sf::Color::White;

        outerTor[i * 2].position = innerPt;
        outerTor[i * 2].color = sf::Color::White;

        outerTor[i * 2 + 1].position = outerPt;
        outerTor[i * 2 + 1].color = sf::Color::Black;
    }

    m_lightMap.draw(innerCircle, sf::BlendAdd);
    m_lightMap.draw(outerTor, sf::BlendAdd);
}

/*
sf::Vector2f FogOfWar::CastRay(const Map &map, const sf::Vector2f origin,
                               const sf::Vector2f dir, const float maxDist) const
{
    // Алгоритм DDA / шагового луча для будущего фонарика:
    // проверяет только TileType::Solid (платформы свет обычно пропускают)
    constexpr float STEP = 4.0f;
    for (float d = 0.0f; d <= maxDist; d += STEP)
    {
        const sf::Vector2f p = origin + dir * d;
        if (map.GetTile(p.x, p.y) == TileType::Solid)
        {
            return p;
        }
    }
    return origin + dir * maxDist;
}
*/

void FogOfWar::Draw(sf::RenderWindow &window)
{
    const sf::View cameraView = window.getView();

    m_lightMap.clear(FOG_COLOR);
    m_lightMap.setView(cameraView);

    DrawRadialLight(m_playerPos, m_visionRadius, m_transparentRadius);
    m_lightMap.display();

    window.setView(window.getDefaultView());
    const sf::Sprite lightSprite(m_lightMap.getTexture());
    window.draw(lightSprite, sf::BlendMultiply);

    window.setView(cameraView);
}

float FogOfWar::GetVisibilityFactor(const sf::Vector2f point) const
{
    const sf::Vector2f diff = point - m_playerPos;

    if (diff.x * diff.x + diff.y * diff.y >= m_visionRadius * m_visionRadius)
    {
        return 0.0;
    }

    const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    const float innerRadius = std::max(0.0f, m_visionRadius - m_transparentRadius);

    if (dist <= innerRadius || m_transparentRadius <= 0)
    {
        return 1.0;
    }

    return 1.0f - (dist - innerRadius) / m_transparentRadius;
}

bool FogOfWar::IsPointVisible(const sf::Vector2f point) const
{
    return GetVisibilityFactor(point) > 0.0f;
}