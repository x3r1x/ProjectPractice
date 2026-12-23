//
// Created by x3r1x on 10/20/26.
//

#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

constexpr auto PLAYER_START_POSITION = sf::Vector2f(500.0, 1975.0);
constexpr float PLAYER_ACCELERATION = 460.0;
constexpr float PLAYER_FRICTION = 510.0;
constexpr float PLAYER_MAX_SPEED = 200.0;
constexpr float PLAYER_GRAVITY = 980.0;
constexpr float PLAYER_JUMP_SPEED = 550.0;
constexpr float PLAYER_MAX_FALL_SPEED = 1000.0;
constexpr float PLAYER_MAX_STAMINA = 100.0;
constexpr float PLAYER_STAMINA_DRAIN = 25.0;
constexpr float PLAYER_STAMINA_REGENERATION = 15.0;
constexpr float PLAYER_STAMINA_SPEED_MULTIPLIER = 1.3;
constexpr float PLAYER_VELOCITY_EPSILON = 1.0;

constexpr auto PLAYER_FRAME_SIZE = sf::Vector2i(300, 690);
constexpr float PLAYER_SPRITE_SCALE = 0.4;
constexpr auto PLAYER_SCALE = sf::Vector2f(PLAYER_SPRITE_SCALE, PLAYER_SPRITE_SCALE);
constexpr float PLAYER_ANIMATION_FRAME_DURATION = 0.16;

constexpr float HUD_WIDTH = 200.0;
constexpr float HUD_HEIGHT = 20.0;
constexpr auto HUD_STAMINA_SIZE = sf::Vector2f(HUD_WIDTH, HUD_HEIGHT);
constexpr auto HUD_STAMINA_BACKGROUND_COLOR = sf::Color(60, 60, 60);
constexpr auto HUD_STAMINA_FILL = sf::Color(50, 200, 80);

constexpr float GAME_CAMERA_ZOOM = 0.4;

constexpr int TILE_SIZE = 50;
constexpr int MAIN_ROOM_WIDTH = 20;
constexpr int MAIN_ROOM_HEIGHT = 41;
constexpr auto MAIN_ROOM_FROM_CIRCUS_SPAWN_POSITION = sf::Vector2f(850.0, 1975.0);
constexpr auto MAIN_ROOM_FROM_ELECTRICAL_SPAWN_POSITION = sf::Vector2f(500.0, 625.0);

constexpr int ENNARD_ROOM_WIDTH = 15;
constexpr int ENNARD_ROOM_HEIGHT = 10;
constexpr auto ENNARD_ROOM_SPAWN_POSITION = sf::Vector2f(100, 425);

constexpr int CIRCUS_BABY_ROOM_WIDTH = 20;
constexpr int CIRCUS_BABY_ROOM_HEIGHT = 16;
constexpr auto CIRCUS_BABY_SPAWN_POSITION = sf::Vector2f(500, 725);

constexpr int ELECTRICAL_ROOM_WIDTH = 12;
constexpr int ELECTRICAL_ROOM_HEIGHT = 10;
constexpr auto ELECTRICAL_SPAWN_POSITION = sf::Vector2f(100, 425);

constexpr float EPSILON = 0.001;
constexpr float INTERACTION_DISTANCE = 25;
constexpr auto INTERACTION_TEXT = "E";
constexpr auto INTERACTION_TEXT_SIZE = 22;
constexpr auto INTERACTION_TEXT_FILL_COLOR = sf::Color::White;

constexpr auto NOTE_BACKGROUND_COLOR = sf::Color(225, 210, 175);
constexpr auto NOTE_BACKGROUND_WIDTH_MULTIPLIER = 0.35;
constexpr auto NOTE_BACKGROUND_HEIGHT_MULTIPLIER = 0.8;
constexpr auto NOTE_SCREEN_WIDTH = 0.3;
constexpr auto NOTE_SCREEN_HEIGHT = 0.1;
constexpr auto NOTE_TEXT_SIZE = 14;
constexpr auto NOTE_TEXT_FILL_COLOR = sf::Color(40, 35, 25);
constexpr auto NOTE_TEXT_OFFSET_X = 30;
constexpr auto NOTE_TEXT_OFFSET_Y = 15;

constexpr auto PAUSE_BACKGROUND_TINT_COLOR = sf::Color(0, 0, 0, 150);
constexpr int PAUSE_TEXT_FONT_SIZE = 44;
constexpr auto PAUSE_TEXT_FILL_COLOR = sf::Color(150, 150, 150);
constexpr int PAUSE_TEXT_OUTLINE_THICKNESS = 8;
constexpr auto PAUSE_TEXT_OUTLINE_COLOR = sf::Color(46, 0, 180);
constexpr auto PAUSE_TEXT_HOVER_COLOR = sf::Color(226, 222, 244);

constexpr auto PAUSE_TEXT = "GAME PAUSED";
constexpr auto PAUSE_TEXT_OFFSET_RATIO = sf::Vector2f(0.5, 0.4);

constexpr auto CONTINUE_TEXT = "CONTINUE";
constexpr auto CONTINUE_TEXT_OFFSET_RATIO = sf::Vector2f(0.5, 0.5);

constexpr auto EXIT_TEXT = "EXIT";
constexpr auto EXIT_TEXT_OFFSET_RATIO = sf::Vector2f(0.5, 0.57);

constexpr auto JUMPSCARE_FRAME_SIZE = sf::Vector2i(468, 264);
constexpr int JUMPSCARE_FRAMES = 14508 / JUMPSCARE_FRAME_SIZE.x;
constexpr float JUMPSCARE_VOLUME = 50.f;
constexpr int JUMPSCARE_FPS = 24;
constexpr float JUMPSCARE_FRAME_DURATION = 1.0 / JUMPSCARE_FPS;

constexpr float FOG_VISION_RADIUS = 100;
constexpr float FOG_TRASPARENT_RADIUS = 45;
constexpr auto FOG_COLOR = sf::Color(45, 45, 55, 255);
constexpr int FOG_CIRCLE_SEGMENTS = 64;

constexpr double FLASHLIGHT_BATTERY_SECONDS = 30.0;
constexpr float FLASHLIGHT_ANGLE_DEG = 50;
constexpr float FLASHLIGHT_TRANSPARENT_ANGLE_DEG = 10;
constexpr int FLASHLIGHT_RAY_COUNT = 100;
constexpr float FLASHLIGHT_RAY_STEP = 3;
constexpr float FLASHLIGHT_FADE_DISTANCE = 1400;

constexpr int ENNARD_ROOM_DOORS_AMOUNT = 3;
constexpr int METAL_DOOR_HEIGHT = 2;
constexpr int CAMERA_STAND_HEIGHT = 2;
constexpr auto METAL_DOOR_TEXTURE = "../assets/png/MetalDoor.png";
constexpr auto CAMERA_STAND_TEXTURE = "../assets/png/CameraStand.png";

constexpr int NIGHT_START_HOUR = 22;
constexpr int ENNARD_START_HOUR = 2;
constexpr int NIGHT_END_HOUR = 6;
constexpr double EXPLORATION_DURATION = 360.0;
constexpr int EXPLORATION_HOURS = 24 - NIGHT_START_HOUR + ENNARD_START_HOUR;
constexpr double EXPLORATION_SECONDS_PER_HOUR = EXPLORATION_DURATION / EXPLORATION_HOURS;
constexpr int ENNARD_NIGHT_HOURS = NIGHT_END_HOUR - ENNARD_START_HOUR;
constexpr double ENNARD_SECONDS_PER_HOUR = 60.0;
constexpr double ENNARD_NIGHT_DURATION = ENNARD_NIGHT_HOURS * ENNARD_SECONDS_PER_HOUR;

constexpr double ENNARD_INITIAL_POWER = 100.0;
constexpr double ENNARD_BASE_DRAIN = 0.2;
constexpr double ENNARD_DOOR_DRAIN = 0.7;
constexpr double ENNARD_MONITOR_DRAIN = 0.5;
constexpr int ENNARD_LOW_POWER = 20;

constexpr auto NIGHT_HUD_SIZE = sf::Vector2f(290.f, 76.f);
constexpr auto NIGHT_CLOCK_SIZE = sf::Vector2f(140.f, 40.f);
constexpr float NIGHT_HUD_MARGIN = 20.f;
constexpr float NIGHT_HUD_PADDING = 14.f;
constexpr unsigned NIGHT_HUD_FONT_SIZE = 20;
constexpr unsigned NIGHT_END_FONT_SIZE = 84;
constexpr auto NIGHT_HUD_BACKGROUND = sf::Color(7, 10, 16, 215);
constexpr auto NIGHT_HUD_NORMAL = sf::Color(124, 230, 186);
constexpr auto NIGHT_HUD_WARNING = sf::Color(255, 188, 89);
constexpr auto NIGHT_HUD_CRITICAL = sf::Color(255, 99, 92);
constexpr auto NIGHT_HUD_INACTIVE = sf::Color(58, 64, 76);
constexpr auto NIGHT_USAGE_BAR_SIZE = sf::Vector2f(24.f, 12.f);
constexpr float NIGHT_USAGE_BAR_GAP = 4.f;
constexpr int NIGHT_MAX_USAGE = ENNARD_ROOM_DOORS_AMOUNT + 2;
