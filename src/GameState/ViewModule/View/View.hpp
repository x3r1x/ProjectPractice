//
// Created by x3r1x on 10/20/26.
//

#ifndef SFML_TEST_VIEW_H
#define SFML_TEST_VIEW_H
#pragma once
#include <array>
#include <vector>
#include "../../Interactable/MetalDoor/MetalDoor.hpp"

#include "../../Entity/Enemy/Enemy/Enemy.hpp"
#include "../Camera/Camera.hpp"
#include "../FogOfWar/FogOfWar.hpp"
#include "../Hud/Hud.hpp"
#include "../IDrawable.hpp"
#include "../MapView/MapView.hpp"

class Player;
class EnnardRoom;
class View
{
    sf::Texture m_metalDoorTexture;
    sf::Texture m_cameraStandTexture;
    sf::Font m_pauseFont;
    sf::Text m_pauseText;
    sf::Text m_continueText;
    sf::Text m_exitText;

    Hud m_hud;
    std::vector<IDrawable *> m_objects;
    sf::RenderWindow &m_window;
    FogOfWar m_fogOfWar;

    Camera m_camera;

    static void HandleButtonHover(sf::Text &text, sf::Vector2f mousePosition);
    void InitPauseText(sf::Text &text, const char *string, sf::Vector2f offsetRatio) const;

public:
    View(sf::RenderWindow &window, MapView &mapView, Player &player, Map& map);

    sf::RenderWindow &GetWindow() const;
    void SetMapPixelSize(sf::Vector2f size);
    void SetIsShowingNote(bool isShowingNote);
    void SetNoteText(const std::string &text);

    void DrawPauseMenu();
    bool IsExitClicked(const sf::Event &event) const;
    bool IsContinueClicked(const sf::Event &event) const;

    void DrawObjects();
    void DrawEnnardRoom(EnnardRoom &room);
    void DrawNightStatus(const EnnardRoom *room, double explorationElapsed);
    void DrawNightComplete();
    void DrawFogAndEntities(Player &player, const std::vector<std::unique_ptr<Enemy>> &enemies);
    void DrawHud();
    void UpdateCamera(sf::Vector2f playerPosition, bool isFlashlightOn);
};

#endif // SFML_TEST_VIEW_H
