//
// Created by x3r1x on 12/13/26.
//

#pragma once

#include <array>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Window/Keyboard.hpp>

#include "../../Entity/Enemy/Ennard/EnnardConfig.hpp"

constexpr std::size_t CAMERA_COUNT = 6;
constexpr auto CAMERA_TEXTURE_PREFIX = "../assets/png/Cam";
constexpr auto CAMERA_TEXTURE_EXTENSION = ".png";
constexpr auto CAMERA_FONT_PATH = "../assets/ttf/Jura-Bold.ttf";

constexpr int CAMERA_EMPTY_FRAME = 0;
constexpr int CAMERA_DISTANT_FRAME = 1;
constexpr int CAMERA_DOOR_FRAME = 2;
constexpr int CAMERA_STANDARD_FRAME_COUNT = 2;
constexpr int CAMERA_DOOR_FRAME_COUNT = 3;

constexpr int CAMERA_NOISE_SIZE = 512;
constexpr float CAMERA_NOISE_INTERVAL = 1.f / 24.f;
constexpr float CAMERA_NOISE_PIXEL_SIZE = 2.f;
constexpr float CAMERA_NOISE_ALPHA = 32.f;
constexpr float CAMERA_STATIC_ALPHA = 215.f;
constexpr float CAMERA_STATIC_DURATION = 0.22f;

constexpr auto CAMERA_CLOSE_HINT = "E   CLOSE";
constexpr auto CAMERA_HINT_MARGIN = sf::Vector2f(24.f, 56.f);
constexpr unsigned CAMERA_HINT_FONT_SIZE = 18;
constexpr float CAMERA_HINT_OUTLINE = 2.f;

constexpr auto CAMERA_REFERENCE_SCREEN = sf::Vector2f(1000.f, 680.f);
constexpr float CAMERA_MAX_SCALE = 1.65f;
constexpr auto CAMERA_MAP_SIZE = sf::Vector2f(320.f, 230.f);
constexpr auto CAMERA_MAP_MARGIN = sf::Vector2f(24.f, 24.f);
constexpr auto CAMERA_BUTTON_SIZE = sf::Vector2f(64.f, 26.f);
constexpr auto CAMERA_PLAYER_LABEL_POSITION = sf::Vector2f(160.f, 176.f);
constexpr auto CAMERA_PLAYER_LABEL = "YOU";
constexpr auto CAMERA_LABEL_PREFIX = "CAM0";
constexpr unsigned CAMERA_PLAYER_FONT_SIZE = 13;
constexpr unsigned CAMERA_BUTTON_FONT_SIZE = 15;

constexpr float CAMERA_ROOM_OUTLINE = 1.25f;
constexpr float CAMERA_BUTTON_OUTLINE = 1.5f;
constexpr auto CAMERA_BORDER_COLOR = sf::Color(197, 197, 191);
constexpr auto CAMERA_ROOM_COLOR = sf::Color(5, 6, 8, 205);
constexpr auto CAMERA_BUTTON_COLOR = sf::Color(7, 8, 10);
constexpr auto CAMERA_SELECTED_COLOR = sf::Color(145, 98, 21);
constexpr auto CAMERA_SELECTED_TEXT_COLOR = sf::Color(255, 230, 160);

constexpr std::array<sf::FloatRect, CAMERA_COUNT> CAMERA_BUTTONS{{
    {{128, 2}, CAMERA_BUTTON_SIZE},
    {{2, 124}, CAMERA_BUTTON_SIZE}, {{254, 124}, CAMERA_BUTTON_SIZE},
    {{36, 174}, CAMERA_BUTTON_SIZE}, {{128, 96}, CAMERA_BUTTON_SIZE}, {{220, 174}, CAMERA_BUTTON_SIZE}
}};

constexpr std::array<sf::FloatRect, 7> CAMERA_ROOMS{{
    {{86, 15}, {148, 42}},
    {{86, 57}, {30, 130}}, {{204, 57}, {30, 130}},
    {{34, 96}, {44, 60}}, {{242, 96}, {44, 60}},
    {{155, 57}, {10, 99}}, {{124, 156}, {72, 72}}
}};

constexpr std::array<sf::FloatRect, 6> CAMERA_MARKERS{{
    {{77, 128}, {10, 12}}, {{233, 128}, {10, 12}},
    {{115, 181}, {10, 12}}, {{195, 181}, {10, 12}},
    {{153, 153}, {14, 6}}, {{150, 191}, {20, 20}}
}};

constexpr std::array CAMERA_DISTANT_POSITIONS{
    EnnardPosition::CAM_1, EnnardPosition::CAM_2, EnnardPosition::CAM_3,
    EnnardPosition::CAM_4_FAR, EnnardPosition::CAM_5_FAR, EnnardPosition::CAM_6_FAR};
constexpr std::array CAMERA_DOOR_POSITIONS{
    EnnardPosition::CAM_4_DOOR, EnnardPosition::CAM_5_DOOR, EnnardPosition::CAM_6_DOOR};

constexpr std::size_t CAMERA_FIRST_DOOR_INDEX = CAMERA_COUNT - CAMERA_DOOR_POSITIONS.size();
static_assert(CAMERA_DISTANT_POSITIONS.size() == CAMERA_COUNT);
