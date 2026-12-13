//
// Created by x3r1x on 10/20/26.
//

#include "View.hpp"

#include <algorithm>
#include <iostream>

#include "../../Entity/Player/Player.hpp"
#include "../../GameConstants.hpp"
#include "../Hud/Hud.hpp"

constexpr auto FONT_PATH = "../assets/ttf/Jura-Bold.ttf";

View::View(sf::RenderWindow &window, MapView &mapView, Player &player, Map& map)
    : m_pauseText(m_pauseFont), m_continueText(m_pauseFont), m_exitText(m_pauseFont),
      m_hud(player, window.getSize()), m_fogOfWar(m_window.getSize(), FOG_VISION_RADIUS, FOG_TRASPARENT_RADIUS, map), m_window(window),
      m_camera(window.getSize().x, window.getSize().y,
               sf::Vector2f(MAIN_ROOM_WIDTH * TILE_SIZE, MAIN_ROOM_HEIGHT * TILE_SIZE))
{
    if (!m_pauseFont.openFromFile(FONT_PATH))
    {
        std::cerr << "Error loading error font!" << std::endl;
        return;
    }

    m_objects.push_back(&mapView);

    InitPauseText(m_pauseText, PAUSE_TEXT, PAUSE_TEXT_OFFSET_RATIO);
    InitPauseText(m_continueText, CONTINUE_TEXT, CONTINUE_TEXT_OFFSET_RATIO);
    InitPauseText(m_exitText, EXIT_TEXT, EXIT_TEXT_OFFSET_RATIO);
}

void View::InitPauseText(sf::Text &text, const char *string, const sf::Vector2f offsetRatio) const
{
    text.setCharacterSize(PAUSE_TEXT_FONT_SIZE);
    text.setOutlineThickness(PAUSE_TEXT_OUTLINE_THICKNESS);
    text.setOutlineColor(PAUSE_TEXT_OUTLINE_COLOR);
    text.setString(string);
    const auto bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.0f);
    text.setPosition({m_window.getSize().x * offsetRatio.x, m_window.getSize().y * offsetRatio.y});
}

sf::RenderWindow &View::GetWindow() const
{
    return m_window;
}

void View::SetMapPixelSize(const sf::Vector2f size)
{
    m_camera.SetMapPixelSize(size);
}

void View::SetNoteText(const std::string &text)
{
    m_hud.SetNoteText(text);
}

void View::SetIsShowingNote(const bool isShowingNote)
{
    m_hud.SetIsShowingNote(isShowingNote);
}

void View::HandleButtonHover(sf::Text &text, const sf::Vector2f mousePosition)
{
    const auto bounds = text.getGlobalBounds();
    const bool hovered = bounds.contains(mousePosition);

    if (hovered)
    {
        text.setFillColor(PAUSE_TEXT_HOVER_COLOR);
    }
    else
    {
        text.setFillColor(PAUSE_TEXT_FILL_COLOR);
    }
}

void View::DrawPauseMenu()
{
    sf::RectangleShape backgroundTint(sf::Vector2f(m_window.getSize()));
    backgroundTint.setFillColor(PAUSE_BACKGROUND_TINT_COLOR);

    const sf::Vector2f mousePos(sf::Mouse::getPosition(m_window));

    HandleButtonHover(m_exitText, mousePos);
    HandleButtonHover(m_continueText, mousePos);

    m_window.draw(backgroundTint);
    m_window.draw(m_pauseText);
    m_window.draw(m_continueText);
    m_window.draw(m_exitText);
}

bool View::IsExitClicked(const sf::Event &event) const
{
    const auto *click = event.getIf<sf::Event::MouseButtonPressed>();

    if (!click || click->button != sf::Mouse::Button::Left)
    {
        return false;
    }

    const auto position = m_window.mapPixelToCoords(click->position, m_window.getDefaultView());

    return m_exitText.getGlobalBounds().contains(position);
}

bool View::IsContinueClicked(const sf::Event &event) const
{
    const auto *click = event.getIf<sf::Event::MouseButtonPressed>();

    if (!click || click->button != sf::Mouse::Button::Left)
    {
        return false;
    }

    const auto position = m_window.mapPixelToCoords(click->position, m_window.getDefaultView());

    return m_continueText.getGlobalBounds().contains(position);
}

void View::DrawFogAndEntities(Player &player, const std::vector<std::unique_ptr<Enemy>> &enemies)
{
    m_fogOfWar.Draw(m_window);

    m_window.setView(m_camera.GetView());

    for (const auto &enemy : enemies)
    {
        const float visibility = m_fogOfWar.GetVisibilityFactor(enemy->GetPosition());
        if (visibility > 0)
        {
            enemy->GetView().SetAlpha(static_cast<std::uint8_t>(visibility * 255.0f));
            enemy->GetView().Draw(m_window);
        }
    }

    player.GetView().Draw(m_window);
}

void View::DrawHud()
{
    m_window.setView(m_window.getDefaultView());
    m_hud.Draw(m_window);
}

void View::DrawObjects()
{
    m_window.setView(m_camera.GetView());

    for (IDrawable *object : m_objects)
    {
        object->Draw(m_window);
    }
}

void View::UpdateCamera(const sf::Vector2f playerPosition, const bool isFlashlightOn)
{
    m_camera.Follow(playerPosition);

    const sf::Vector2i mousePixelPos = sf::Mouse::getPosition(m_window);
    const sf::Vector2f mouseWorldPos = m_window.mapPixelToCoords(mousePixelPos, m_camera.GetView());

    m_fogOfWar.Update(playerPosition, isFlashlightOn, mouseWorldPos);
}
void View::DrawMetalDoors(const std::array<MetalDoor, 3> &doors, DoorSide threat)
{
    const auto panel = [this](float x, float y, float width, float height, sf::Color color)
    {
        sf::RectangleShape shape({width, height});
        shape.setPosition({x, y});
        shape.setFillColor(color);
        m_window.draw(shape);
    };

    for (const auto &door : doors)
    {
        const auto side = door.GetDoorSide();
        const float x = (2.f + 3.f * static_cast<int>(side)) * TILE_SIZE;
        const float y = (side == DoorSide::Front ? 2.f : 4.f) * TILE_SIZE;
        const float width = 2.f * TILE_SIZE;
        const float height = 3.f * TILE_SIZE;
        const bool closed = door.GetIsClosed();
        panel(x - 7, y - 14, width + 14, height + 20, {38, 45, 54});
        panel(x, y, width, height, {6, 9, 14});
        for (int i = 0; i < (closed ? 10 : 1); ++i)
        {
            const float top = y + i * height / 10;
            panel(x, top, width, height / 10 - 1, {91, 104, 119});
            panel(x, top, width, 2, {154, 164, 174});
        }
        panel(x + 3, y - 10, width - 6, 5, threat == side ? sf::Color(255, 58, 46)
                                                        : sf::Color(67, 83, 91));
    }
}

void View::DrawDoorStatus(const std::array<MetalDoor, 3> &doors)
{
    const auto screen = m_window.getDefaultView().getSize();
    const float spacing = std::min(210.f, screen.x / 3.f);
    constexpr std::array labels{"1  LEFT", "2  FRONT", "3  RIGHT"};
    for (const auto &door : doors)
    {
        const auto side = door.GetDoorSide();
        const auto label = labels.at(static_cast<std::size_t>(side));
        const bool closed = door.GetIsClosed();
        const float center = screen.x / 2 + (static_cast<int>(side) - 1) * spacing;
        sf::RectangleShape plate({spacing - 8, 36});
        plate.setPosition({center - spacing / 2 + 4, screen.y - 56});
        plate.setFillColor({14, 19, 26, 235});
        m_window.draw(plate);

        sf::Text text(m_pauseFont, std::string(label) + (closed ? "  CLOSED" : "  OPEN"), 16);
        text.setFillColor(closed ? sf::Color(105, 229, 193) : sf::Color(255, 194, 101));
        text.setOrigin(text.getLocalBounds().getCenter());
        text.setPosition({center, screen.y - 38});
        m_window.draw(text);
    }
}
