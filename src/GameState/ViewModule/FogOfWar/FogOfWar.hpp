//
// Created by gleb.ryzhov on 11/28/26.
//

#ifndef SFML_TEST_FOGOFWAR_HPP
#define SFML_TEST_FOGOFWAR_HPP
#include <SFML/Graphics/RenderTexture.hpp>
#include "../../Entity/Map/Map.hpp"

class FogOfWar: public IDrawable
{
    sf::RenderTexture m_lightMap;
    sf::Vector2f m_playerPos;
    float m_visionRadius;
    float m_transparentRadius;

    bool m_isFlashlightOn;
    float m_flashlightAngle;
    float m_maxRayDist;
    Map& m_map;

    sf::VertexArray m_flashlightCone;

    void DrawRadialLight(sf::Vector2f center, float radius, float transparentRadius);

    void BuildFlashlightCone();

    static bool IsLightBlocker(TileType tile);
    float CastRayUntilWall(sf::Vector2f origin, sf::Vector2f dir, float maxDist) const;
    float GetRadialVisibility(sf::Vector2f point) const;
    float GetFlashlightVisibility(sf::Vector2f point) const;
public:
    explicit FogOfWar(sf::Vector2u windowSize, float visionRadius, float transparentRadius, Map& map);

    void Update(sf::Vector2f playerPosition,
                bool isFlashlightOn, sf::Vector2f aimWorldPos);
    void Draw(sf::RenderWindow &window) override;

    bool IsPointVisible(sf::Vector2f point) const;
    float GetVisibilityFactor(sf::Vector2f point) const;
};

#endif // SFML_TEST_FOGOFWAR_HPP
