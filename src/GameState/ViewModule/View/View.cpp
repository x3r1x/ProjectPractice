//
// Created by x3r1x on 10/20/26.
//

#include "View.hpp"

#include <algorithm>
#include <iostream>

#include "../../Entity/Map/EnnardRoom/EnnardRoom.hpp"
#include "../../Entity/Player/Player.hpp"
#include "../../GameConstants.hpp"
#include "../Hud/Hud.hpp"

constexpr auto FONT_PATH = "../assets/ttf/Jura-Bold.ttf";

View::View(sf::RenderWindow &window, MapView &mapView, Player &player, Map &map)
    : m_pauseText(m_pauseFont), m_continueText(m_pauseFont), m_exitText(m_pauseFont),
      m_hud(player, window.getSize()),
      m_fogOfWar(m_window.getSize(), FOG_VISION_RADIUS, FOG_TRASPARENT_RADIUS, map),
      m_window(window),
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

void View::DrawEnnardRoom(EnnardRoom &room)
{
    if (!m_metalDoorTexture.getSize().x && !m_metalDoorTexture.loadFromFile(METAL_DOOR_TEXTURE))
    {
        return;
    }
    if (!m_cameraStandTexture.getSize().x &&
        !m_cameraStandTexture.loadFromFile(CAMERA_STAND_TEXTURE))
    {
        return;
    }

    const auto doorSize = m_metalDoorTexture.getSize();
    const sf::Vector2i frameSize{static_cast<int>(doorSize.x / 2), static_cast<int>(doorSize.y)};
    sf::Sprite doorSprite(m_metalDoorTexture);
    for (const auto &door : room.GetDoors())
    {
        const auto bounds = door.GetBounds();
        const int offset = door.GetIsClosed() ? frameSize.x : 0;
        doorSprite.setTextureRect({{offset, 0}, frameSize});
        doorSprite.setScale({bounds.size.x / frameSize.x, bounds.size.y / frameSize.y});
        doorSprite.setPosition(bounds.position);
        m_window.draw(doorSprite);

        if (room.GetThreatenedDoor() == door.GetDoorSide())
        {
            sf::RectangleShape warning({bounds.size.x, 3.f});
            warning.setFillColor(sf::Color::Red);
            warning.setPosition(bounds.position);
            m_window.draw(warning);
        }
    }

    const auto bounds = room.GetCameraStand().GetBounds();
    const auto size = m_cameraStandTexture.getSize();
    sf::Sprite stand(m_cameraStandTexture);
    stand.setPosition(bounds.position);
    stand.setScale({bounds.size.x / size.x, bounds.size.y / size.y});
    m_window.draw(stand);
}

void View::DrawNightStatus(const EnnardRoom *room, double explorationElapsed)
{
    const double hours = room ? ENNARD_START_HOUR + room->GetElapsedSeconds() / ENNARD_SECONDS_PER_HOUR
                              : NIGHT_START_HOUR + explorationElapsed / EXPLORATION_SECONDS_PER_HOUR;
    const int totalMinutes = static_cast<int>(hours * 60);
    const int hour = totalMinutes / 60 % 24;
    const int minute = totalMinutes % 60;
    const std::string clock = std::to_string(hour % 12 == 0 ? 12 : hour % 12) +
                              (minute < 10 ? ":0" : ":") + std::to_string(minute) +
                              (hour < 12 ? " AM" : " PM");

    m_window.setView(m_window.getDefaultView());
    const auto screen = m_window.getView().getSize();
    const auto size = room ? NIGHT_HUD_SIZE : NIGHT_CLOCK_SIZE;
    const sf::Vector2f origin{screen.x - size.x - NIGHT_HUD_MARGIN, NIGHT_HUD_MARGIN};
    sf::RectangleShape panel(size);
    panel.setPosition(origin);
    panel.setFillColor(NIGHT_HUD_BACKGROUND);
    m_window.draw(panel);

    const float right = origin.x + size.x - NIGHT_HUD_PADDING;
    const float top = origin.y + NIGHT_HUD_PADDING / 2.f;
    sf::Text text(m_pauseFont, clock, NIGHT_HUD_FONT_SIZE);
    text.setPosition({right - text.getLocalBounds().size.x, top});
    m_window.draw(text);
    if (!room)
        return;

    const int power = room->GetPowerPercent();
    text.setString("POWER  " + std::to_string(power) + "%");
    text.setPosition({origin.x + NIGHT_HUD_PADDING, top});
    text.setFillColor(power <= ENNARD_LOW_POWER ? NIGHT_HUD_CRITICAL : NIGHT_HUD_NORMAL);
    m_window.draw(text);

    text.setFillColor(sf::Color::White);
    const float row = top + NIGHT_HUD_SIZE.y / 2.f;
    text.setString(power > 0 ? "USAGE" : "POWER OUT");
    text.setPosition({origin.x + NIGHT_HUD_PADDING, row});
    m_window.draw(text);

    if (power == 0)
        return;

    const int usage = room->GetUsage();
    const float step = NIGHT_USAGE_BAR_SIZE.x + NIGHT_USAGE_BAR_GAP;
    sf::RectangleShape bar(NIGHT_USAGE_BAR_SIZE);
    for (int i = 0; i < NIGHT_MAX_USAGE; ++i)
    {
        const auto color = i < 2 ? NIGHT_HUD_NORMAL : i < 4 ? NIGHT_HUD_WARNING : NIGHT_HUD_CRITICAL;
        bar.setFillColor(i < usage ? color : NIGHT_HUD_INACTIVE);
        bar.setPosition({right - (NIGHT_MAX_USAGE - i) * step + NIGHT_USAGE_BAR_GAP,
                         row + NIGHT_HUD_PADDING / 2.f});
        m_window.draw(bar);
    }
}

void View::DrawNightComplete()
{
    m_window.setView(m_window.getDefaultView());
    m_window.clear(sf::Color::Black);
    sf::Text time(m_pauseFont, std::to_string(NIGHT_END_HOUR) + " AM", NIGHT_END_FONT_SIZE);
    time.setOrigin(time.getLocalBounds().getCenter());
    time.setPosition(m_window.getView().getCenter());
    m_window.draw(time);
}
