//
// Created by x3r1x on 12/13/26.
//

#pragma once

#include <array>
#include <SFML/Graphics.hpp>

#include "SecurityCameraConstants.hpp"

class SecurityCameraView
{
    sf::RenderWindow &m_window;
    sf::Font m_font;
    std::array<sf::Texture, CAMERA_COUNT> m_textures;
    std::array<sf::FloatRect, CAMERA_BUTTONS.size()> m_buttons = CAMERA_BUTTONS;
    std::array<sf::FloatRect, CAMERA_ROOMS.size()> m_rooms = CAMERA_ROOMS;
    std::array<sf::FloatRect, CAMERA_MARKERS.size()> m_markers = CAMERA_MARKERS;
    sf::Vector2f m_playerLabel;
    float m_mapScale;
    std::size_t m_selected = 0;

    sf::Texture m_noise;
    sf::Vector2i m_noiseOffset;
    float m_noiseElapsed = 0.f;
    float m_staticRemaining = 0.f;
    int m_previousFrame = CAMERA_EMPTY_FRAME;
    bool m_wasOpen = false;

    void InitNoise();
    void DrawInterference() const;
    void DrawMap() const;

public:
    explicit SecurityCameraView(sf::RenderWindow &window);
    void HandleEvent(const sf::Event &event);
    void Update(float deltaTime, EnnardPosition position, bool isOpen);
    void Draw(EnnardPosition position);
};
