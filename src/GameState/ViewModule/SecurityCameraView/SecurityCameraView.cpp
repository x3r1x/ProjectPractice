//
// Created by x3r1x on 12/13/26.
//

#include "SecurityCameraView.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>

#include "../../../utils.hpp"

namespace
{
int GetFrameIndex(std::size_t camera, EnnardPosition position)
{
    if (position == CAMERA_DISTANT_POSITIONS[camera])
    {
        return CAMERA_DISTANT_FRAME;
    }

    if (camera >= CAMERA_FIRST_DOOR_INDEX &&
        position == CAMERA_DOOR_POSITIONS[camera - CAMERA_FIRST_DOOR_INDEX])
    {
        return CAMERA_DOOR_FRAME;
    }

    return CAMERA_EMPTY_FRAME;
}

sf::IntRect GetCameraFrame(std::size_t camera, EnnardPosition position, sf::Vector2u size)
{
    const bool hasDoor = camera >= CAMERA_FIRST_DOOR_INDEX;
    const int frameCount = hasDoor ? CAMERA_DOOR_FRAME_COUNT : CAMERA_STANDARD_FRAME_COUNT;
    const int width = static_cast<int>(size.x) / frameCount;
    const int frame = GetFrameIndex(camera, position);
    return {{frame * width, 0}, {width, static_cast<int>(size.y)}};
}
} // namespace

SecurityCameraView::SecurityCameraView(sf::RenderWindow &window)
    : m_window(window), m_font(CAMERA_FONT_PATH)
{
    InitNoise();
    const auto screen = window.getDefaultView().getSize();

    m_mapScale = std::min({screen.x / CAMERA_REFERENCE_SCREEN.x,
                           screen.y / CAMERA_REFERENCE_SCREEN.y, CAMERA_MAX_SCALE});
    const auto origin = screen - (CAMERA_MAP_SIZE + CAMERA_MAP_MARGIN) * m_mapScale;
    m_playerLabel = origin + CAMERA_PLAYER_LABEL_POSITION * m_mapScale;

    const auto place = [&](sf::FloatRect &rect)
    {
        rect.position = origin + rect.position * m_mapScale;
        rect.size *= m_mapScale;
    };

    for (auto &room : m_rooms)
    {
        place(room);
    }
    for (auto &marker : m_markers)
    {
        place(marker);
    }

    for (std::size_t i = 0; i < m_textures.size(); ++i)
    {
        place(m_buttons[i]);
        const auto path = CAMERA_TEXTURE_PREFIX + std::to_string(i + 1) + CAMERA_TEXTURE_EXTENSION;

        if (!m_textures[i].loadFromFile(path))
        {
            std::cerr << "Could not load camera: " << path << std::endl;
        }
    }
}

void SecurityCameraView::InitNoise()
{
    sf::Image image({CAMERA_NOISE_SIZE, CAMERA_NOISE_SIZE});
    std::mt19937 random;
    std::uniform_int_distribution<int> grain(0, 255);

    for (unsigned y = 0; y < CAMERA_NOISE_SIZE; ++y)
    {
        for (unsigned x = 0; x < CAMERA_NOISE_SIZE; ++x)
        {
            const auto value = static_cast<std::uint8_t>(grain(random));
            image.setPixel({x, y}, {value, value, value});
        }
    }

    if (!m_noise.loadFromImage(image))
    {
        std::cerr << "Could not create camera noise texture" << std::endl;
    }
    m_noise.setRepeated(true);
}

void SecurityCameraView::Update(float deltaTime, EnnardPosition position, bool isOpen)
{
    if (!isOpen)
    {
        m_wasOpen = false;
        return;
    }

    const int frame = GetFrameIndex(m_selected, position);
    if (!m_wasOpen || frame != m_previousFrame)
    {
        m_staticRemaining = CAMERA_STATIC_DURATION;
    }
    else
    {
        m_staticRemaining = std::max(0.f, m_staticRemaining - deltaTime);
    }
    m_previousFrame = frame;
    m_wasOpen = true;

    m_noiseElapsed += deltaTime;
    if (m_noiseElapsed >= CAMERA_NOISE_INTERVAL)
    {
        m_noiseElapsed = std::fmod(m_noiseElapsed, CAMERA_NOISE_INTERVAL);
        m_noiseOffset.x = GenerateRandomNumber(0, CAMERA_NOISE_SIZE);
        m_noiseOffset.y = GenerateRandomNumber(0, CAMERA_NOISE_SIZE);
    }
}

void SecurityCameraView::DrawInterference() const
{
    if (m_noise.getSize().x == 0)
        return;

    const auto screen = m_window.getView().getSize();
    const float burst = m_staticRemaining / CAMERA_STATIC_DURATION;
    const float alpha = CAMERA_NOISE_ALPHA + (CAMERA_STATIC_ALPHA - CAMERA_NOISE_ALPHA) * burst;
    
    const int width = static_cast<int>(std::ceil(screen.x / CAMERA_NOISE_PIXEL_SIZE));
    const int height = static_cast<int>(std::ceil(screen.y / CAMERA_NOISE_PIXEL_SIZE));
    
    sf::Sprite noise(m_noise, {m_noiseOffset, {width, height}});
    noise.setScale({CAMERA_NOISE_PIXEL_SIZE, CAMERA_NOISE_PIXEL_SIZE});
    noise.setColor({255, 255, 255, static_cast<std::uint8_t>(alpha)});
    m_window.draw(noise);
}

void SecurityCameraView::HandleEvent(const sf::Event &event)
{
    const auto *click = event.getIf<sf::Event::MouseButtonPressed>();
    if (click && click->button == sf::Mouse::Button::Left)
    {
        const auto point = m_window.mapPixelToCoords(click->position, m_window.getDefaultView());
        for (std::size_t i = 0; i < m_buttons.size(); ++i)
        {
            if (i != m_selected && m_buttons[i].contains(point))
            {
                m_selected = i;
                m_staticRemaining = CAMERA_STATIC_DURATION;
                break;
            }
        }
    }
}

void SecurityCameraView::Draw(EnnardPosition position)
{
    m_window.setView(m_window.getDefaultView());
    const auto screen = m_window.getView().getSize();
    const auto &texture = m_textures[m_selected];
    const auto frame = GetCameraFrame(m_selected, position, texture.getSize());
    
    if (frame.size.x > 0 && frame.size.y > 0)
    {
        sf::Sprite feed(texture, frame);
        const float scale = std::max(screen.x / frame.size.x, screen.y / frame.size.y);
        feed.setOrigin(sf::Vector2f(frame.size) / 2.f);
        feed.setPosition(screen / 2.f);
        feed.setScale({scale, scale});
        m_window.draw(feed);
    }

    DrawInterference();

    sf::Text hint(m_font, CAMERA_CLOSE_HINT, CAMERA_HINT_FONT_SIZE);
    hint.setPosition({CAMERA_HINT_MARGIN.x, screen.y - CAMERA_HINT_MARGIN.y});
    hint.setOutlineThickness(CAMERA_HINT_OUTLINE);
    m_window.draw(hint);
    DrawMap();
}

void SecurityCameraView::DrawMap() const
{
    const auto mouse = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
    sf::RectangleShape box;
    box.setOutlineThickness(CAMERA_ROOM_OUTLINE * m_mapScale);
    box.setOutlineColor(CAMERA_BORDER_COLOR);
    box.setFillColor(CAMERA_ROOM_COLOR);
    for (const auto &room : m_rooms)
    {
        box.setPosition(room.position);
        box.setSize(room.size);
        m_window.draw(box);
    }

    box.setOutlineThickness(0);
    box.setFillColor(CAMERA_BORDER_COLOR);
    for (const auto &marker : m_markers)
    {
        box.setPosition(marker.position);
        box.setSize(marker.size);
        m_window.draw(box);
    }

    sf::Text label(m_font, CAMERA_PLAYER_LABEL,
                   static_cast<unsigned>(CAMERA_PLAYER_FONT_SIZE * m_mapScale));
    label.setOrigin(label.getLocalBounds().getCenter());
    label.setPosition(m_playerLabel);
    m_window.draw(label);

    label.setCharacterSize(static_cast<unsigned>(CAMERA_BUTTON_FONT_SIZE * m_mapScale));
    box.setOutlineThickness(CAMERA_BUTTON_OUTLINE * m_mapScale);
    
    for (std::size_t i = 0; i < m_buttons.size(); ++i)
    {
        const auto &bounds = m_buttons[i];
        const bool hovered = bounds.contains(mouse);
        box.setPosition(bounds.position);
        box.setSize(bounds.size);
        box.setFillColor(i == m_selected ? CAMERA_SELECTED_COLOR : CAMERA_BUTTON_COLOR);
        box.setOutlineColor(hovered ? sf::Color::White : CAMERA_BORDER_COLOR);
        m_window.draw(box);

        label.setString(CAMERA_LABEL_PREFIX + std::to_string(i + 1));
        label.setFillColor(i == m_selected ? CAMERA_SELECTED_TEXT_COLOR : sf::Color::White);
        label.setOrigin(label.getLocalBounds().getCenter());
        label.setPosition(bounds.getCenter());
        m_window.draw(label);
    }
}
