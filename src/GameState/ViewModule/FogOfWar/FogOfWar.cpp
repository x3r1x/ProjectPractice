//
// Created by gleb.ryzhov on 11/28/26.
//

#include "FogOfWar.hpp"

#include <cmath>
#include <algorithm>
#include "../../../utils.hpp"

namespace
{
constexpr float DEG_TO_RAD = PI / 180;
}

FogOfWar::FogOfWar(const sf::Vector2u windowSize, const float visionRadius,
                   const float transparentRadius, Map& map)
    : m_lightMap(windowSize), m_map(map)
{
    m_visionRadius = visionRadius;
    m_transparentRadius = transparentRadius;

    m_isFlashlightOn = false;
    m_flashlightAngle = 0;

    constexpr float ROOM_W = MAIN_ROOM_WIDTH * TILE_SIZE;
    constexpr float ROOM_H = MAIN_ROOM_HEIGHT * TILE_SIZE;

    m_maxRayDist = std::hypot(ROOM_W, ROOM_H) + TILE_SIZE * 2.0f;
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

bool FogOfWar::IsLightBlocker(const TileType tile)
{
    return tile == TileType::Solid;
}

float FogOfWar::CastRayUntilWall(const sf::Vector2f origin, const sf::Vector2f dir,
                                 const float maxDist) const
{
    for (float destination = 0.0f; destination <= maxDist; destination += FLASHLIGHT_RAY_STEP)
    {
        const sf::Vector2f pixel = origin + dir * destination;

        if (IsLightBlocker(m_map.GetTile(pixel.x, pixel.y)))
        {
            return destination;
        }
    }

    return maxDist;
}

void FogOfWar::Draw(sf::RenderWindow &window)
{
    const sf::View cameraView = window.getView();

    m_lightMap.clear(FOG_COLOR);
    m_lightMap.setView(cameraView);

    DrawRadialLight(m_playerPos, m_visionRadius, m_transparentRadius);

    if (m_isFlashlightOn)
    {
        m_lightMap.draw(m_flashlightCone, sf::BlendAdd);
    }

    m_lightMap.display();

    window.setView(window.getDefaultView());
    const sf::Sprite lightSprite(m_lightMap.getTexture());
    window.draw(lightSprite, sf::BlendMultiply);

    window.setView(cameraView);
}

float FogOfWar::GetRadialVisibility(const sf::Vector2f point) const
{
    const sf::Vector2f diff = point - m_playerPos;

    if (diff.x * diff.x + diff.y * diff.y >= m_visionRadius * m_visionRadius)
    {
        return 0;
    }

    const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    const float innerRadius = std::max(0.0f, m_visionRadius - m_transparentRadius);

    if (dist <= innerRadius || m_transparentRadius <= 0)
    {
        return 1;
    }

    return 1 - (dist - innerRadius) / m_transparentRadius;
}

void FogOfWar::Update(const sf::Vector2f playerPosition, const bool isFlashlightOn, const sf::Vector2f aimWorldPos)
{
    m_playerPos = playerPosition;
    m_isFlashlightOn = isFlashlightOn;

    if (m_isFlashlightOn)
    {
        const sf::Vector2f aim = aimWorldPos - m_playerPos;
        if (aim.x != 0 || aim.y != 0)
        {
            m_flashlightAngle = std::atan2(aim.y, aim.x);
        }
        BuildFlashlightCone();
    }
}

void FogOfWar::BuildFlashlightCone()
{
    m_flashlightCone.setPrimitiveType(sf::PrimitiveType::TriangleFan);
    m_flashlightCone.resize(FLASHLIGHT_RAY_COUNT + 2);

    m_flashlightCone[0].position = m_playerPos;
    m_flashlightCone[0].color = sf::Color::White;

    constexpr float halfSpread = FLASHLIGHT_ANGLE_DEG * 0.5f * DEG_TO_RAD;
    constexpr float transparentEdgeRad = FLASHLIGHT_TRANSPARENT_ANGLE_DEG * DEG_TO_RAD;
    constexpr float innerSpread = std::max(0.0f, halfSpread - transparentEdgeRad);

    const float startAngle = m_flashlightAngle - halfSpread;
    constexpr float totalSpread = halfSpread * 2.0f;

    for (int i = 0; i <= FLASHLIGHT_RAY_COUNT; ++i)
    {
        const float transition = static_cast<float>(i) / FLASHLIGHT_RAY_COUNT;
        const float rayAngle = startAngle + transition * totalSpread;
        const sf::Vector2f direction{std::cos(rayAngle), std::sin(rayAngle)};

        const float hitDist = CastRayUntilWall(m_playerPos, direction, m_maxRayDist);
        const sf::Vector2f endPoint = m_playerPos + direction * hitDist;

        const float distIntensity = std::clamp(1.0f - (hitDist / FLASHLIGHT_FADE_DISTANCE) * 0.35f, 0.65f, 1.0f);

        const float offsetFromCenter = std::abs(rayAngle - m_flashlightAngle);
        float angleIntensity = 1.0f;
        if (offsetFromCenter > innerSpread && transparentEdgeRad > 0.0f)
        {
            angleIntensity = std::clamp(1.0f - (offsetFromCenter - innerSpread) / transparentEdgeRad, 0.0f, 1.0f);
        }

        const auto brightness = static_cast<std::uint8_t>(255.0f * distIntensity * angleIntensity);

        m_flashlightCone[i + 1].position = endPoint;
        m_flashlightCone[i + 1].color = sf::Color(brightness, brightness, brightness, 255);
    }
}

float FogOfWar::GetFlashlightVisibility(const sf::Vector2f point) const
{
    if (!m_isFlashlightOn)
    {
        return 0;
    }

    const sf::Vector2f diff = point - m_playerPos;
    const float distSq = diff.x * diff.x + diff.y * diff.y;

    if (distSq < 0.0001f)
    {
        return 0.0f;
    }

    const float angleToPoint = std::atan2(diff.y, diff.x);
    const float angleDiff = std::abs(NormalizeAngleDiff(angleToPoint, m_flashlightAngle));
    constexpr float halfSpread = (FLASHLIGHT_ANGLE_DEG * 0.5f) * DEG_TO_RAD;

    if (angleDiff > halfSpread)
    {
        return 0.0f;
    }

    const float dist = std::sqrt(distSq);
    const sf::Vector2f dir = diff / dist;
    const float wallDist = CastRayUntilWall(m_playerPos, dir, dist);

    if (wallDist + FLASHLIGHT_RAY_STEP < dist)
    {
        return 0;
    }

    const float distFactor = std::clamp(1 - (dist / FLASHLIGHT_FADE_DISTANCE), 0.15f, 1.0f);

    constexpr float transparentEdgeRad = FLASHLIGHT_TRANSPARENT_ANGLE_DEG * DEG_TO_RAD;
    const float innerSpread = halfSpread - transparentEdgeRad;
    float angleFactor = 1;
    if (angleDiff > innerSpread && transparentEdgeRad > 0)
    {
        angleFactor = std::clamp(1 - (angleDiff - innerSpread) / transparentEdgeRad, 0.0f, 1.0f);
    }

    return distFactor * angleFactor;
}

float FogOfWar::GetVisibilityFactor(const sf::Vector2f point) const
{
    return std::max(GetRadialVisibility(point), GetFlashlightVisibility(point));
}

bool FogOfWar::IsPointVisible(const sf::Vector2f point) const
{
    return GetVisibilityFactor(point) > 0.0f;
}