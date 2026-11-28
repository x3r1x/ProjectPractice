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

    // В будущем сюда добавятся параметры фонарика:
    // sf::Vector2f m_aimDirection{1.0f, 0.0f};
    // bool m_isFlashlightOn = false;

    void DrawRadialLight(sf::Vector2f center, float radius, float transparentRadius);

    // Заготовка под фонарик/тени (Raycasting по тайлам карты):
    sf::Vector2f CastRay(const Map &map, sf::Vector2f origin, sf::Vector2f dir, float maxDist) const;

public:
    explicit FogOfWar(sf::Vector2u windowSize, float visionRadius, float transparentRadius);

    void Update(sf::Vector2f playerPosition, const Map &map);
    void Draw(sf::RenderWindow &window) override;

    bool IsPointVisible(sf::Vector2f point) const;
    float GetVisibilityFactor(sf::Vector2f point) const;
};

#endif // SFML_TEST_FOGOFWAR_HPP
