//
// Created by x3r1x on 11/3/26.
//

#include "NewspaperState.hpp"
#include "NewspaperConstants.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

NewspaperState::NewspaperState(sf::RenderWindow &window, const std::string& imagePath,
                               const std::string& musicPath, std::function<void()> onContinue)
    : m_window(window), m_sprite(m_texture), m_onContinue(std::move(onContinue))
{
    if (!m_texture.loadFromFile(imagePath))
    {
        throw std::runtime_error("Failed to load newspaper!");
    }

    m_texture.setSmooth(true);
    m_sprite.setTextureRect(sf::IntRect({0, 0}, sf::Vector2i(m_texture.getSize())));

    if (m_music.openFromFile(musicPath))
    {
        m_music.setSpatializationEnabled(false);
        m_music.play();
    }

    m_clock.restart();
}

void NewspaperState::HandleEvent(const sf::Event &event)
{
    if (m_clock.getElapsedTime().asSeconds() < NewspaperConstants::CONTINUE_DELAY)
    {
        return;
    }

    const auto *key = event.getIf<sf::Event::KeyPressed>();
    const auto *mouse = event.getIf<sf::Event::MouseButtonPressed>();

    if ((key && (key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Space)) ||
        (mouse && mouse->button == sf::Mouse::Button::Left))
    {
        m_music.stop();
        m_onContinue();
    }
}

void NewspaperState::Update(float) {}

void NewspaperState::Draw()
{
    using namespace NewspaperConstants;

    m_window.setView(m_window.getDefaultView());

    const auto viewSize = m_window.getView().getSize();
    const auto imageSize = sf::Vector2f(m_texture.getSize());
    const float scale = std::min(viewSize.x / imageSize.x, viewSize.y / imageSize.y);

    m_sprite.setScale({scale, scale});
    m_sprite.setPosition((viewSize - imageSize * scale) / 2.f);

    const float elapsed = m_clock.getElapsedTime().asSeconds();
    const float progress = std::min(elapsed / FADE_DURATION, 1.f);
    const float fade = progress * progress * (3.f - 2.f * progress);

    const float phase = std::fmod(elapsed, FLICKER_INTERVAL);
    const float firstDip = std::max(0.f, 1.f - std::abs(phase - FIRST_DIP_TIME) / FIRST_DIP_HALF_WIDTH);
    const float secondDip = std::max(0.f, 1.f - std::abs(phase - SECOND_DIP_TIME) / SECOND_DIP_HALF_WIDTH);
    const float brightness = 1.f - FIRST_DIP_INTENSITY * firstDip - SECOND_DIP_INTENSITY * secondDip;
    auto color = sf::Color::White;
    color.a = static_cast<unsigned char>(color.a * fade * brightness);
    m_sprite.setColor(color);

    m_window.draw(m_sprite);
}
