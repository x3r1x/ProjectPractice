//
// Created by x3r1x on 10/21/26.
//

#include "Hud.hpp"

#include <iostream>

#include "../../Entity/Player/Player.hpp"
#include "../../GameConstants.hpp"
#include "../../../AppConstants.hpp"

constexpr auto FONT_PATH = "../assets/ttf/Jura-Bold.ttf";

Hud::Hud(const Player &player, sf::Vector2u windowSize) : m_player(player), m_noteText(m_noteFont), m_windowSize(windowSize)
{
    m_staminaBackground.setSize(HUD_STAMINA_SIZE);
    m_staminaBackground.setPosition({20, 20});
    m_staminaBackground.setFillColor(HUD_STAMINA_BACKGROUND_COLOR);

    m_staminaFill.setPosition({20, 20});
    m_staminaFill.setFillColor(HUD_STAMINA_FILL);

    if (!m_noteFont.openFromFile(FONT_PATH))
    {
        std::cerr << "Error reading HUD note font!" << std::endl;
    }

    m_noteBackground.setSize(
        {static_cast<float>(windowSize.x * NOTE_BACKGROUND_WIDTH_MULTIPLIER),
         static_cast<float>(windowSize.y * NOTE_BACKGROUND_HEIGHT_MULTIPLIER)});

    m_noteBackground.setFillColor(NOTE_BACKGROUND_COLOR);
    m_noteBackground.setPosition({static_cast<float>(windowSize.x * NOTE_SCREEN_WIDTH),
                                  static_cast<float>(windowSize.y * NOTE_SCREEN_HEIGHT)});

    m_noteText.setCharacterSize(NOTE_TEXT_SIZE);
    m_noteText.setFillColor(NOTE_TEXT_FILL_COLOR);

    m_noteText.setPosition({static_cast<float>(windowSize.x * NOTE_SCREEN_WIDTH + NOTE_TEXT_OFFSET_X),
                            static_cast<float>(windowSize.y * NOTE_SCREEN_HEIGHT + NOTE_TEXT_OFFSET_Y)});
}

void Hud::SetNoteText(const std::string &text)
{
    m_noteText.setString(text);
}

void Hud::SetIsShowingNote(const bool isShowingNote)
{
    m_isShowingNote = isShowingNote;
}

void Hud::Draw(sf::RenderWindow &window)
{
    const float hudLeftRatio = m_player.GetStamina() / PLAYER_MAX_STAMINA;
    m_staminaFill.setSize({HUD_WIDTH * hudLeftRatio, HUD_HEIGHT});

    window.draw(m_staminaBackground);
    window.draw(m_staminaFill);

    const int charge = m_player.GetFlashlightPercent();
    sf::Text battery(m_noteFont, "FLASHLIGHT  " + std::to_string(charge) + "%", 16);
    battery.setPosition({20.f, 20.f + HUD_HEIGHT + 6.f});
    battery.setFillColor(charge <= 20 ? NIGHT_HUD_CRITICAL : NIGHT_HUD_WARNING);
    battery.setOutlineColor(sf::Color::Black);
    battery.setOutlineThickness(1.f);
    window.draw(battery);

    if (m_isShowingNote)
    {
        window.draw(m_noteBackground);
        window.draw(m_noteText);
    }
}