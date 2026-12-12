//
// Created by x3r1x on 11/3/26.
//

#pragma once

#include <functional>
#include <string>

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>

#include "../IState.hpp"

class NewspaperState : public IState
{
    sf::RenderWindow &m_window;
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    sf::Music m_music;
    std::function<void()> m_onContinue;
    sf::Clock m_clock;

public:
    NewspaperState(sf::RenderWindow &window, const std::string& imagePath,
                   const std::string& musicPath, std::function<void()> onContinue);

    void HandleEvent(const sf::Event &event) override;
    void Update(float deltaTime) override;
    void Draw() override;
};
