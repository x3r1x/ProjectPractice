//
// Created by x3r1x on 11/18/26.
//

#pragma once
#include <map>

#include <SFML/System/Vector2.hpp>

#include "EnemyType.hpp"
#include "EnemyVoiceConfig.hpp"

constexpr float ENEMY_VOICE_DEFAULT_DELAY_SECONDS = 6.f;

inline const std::map<EnemyType, EnemyVoiceConfig> ENEMY_VOICE_CONFIGS{
    {EnemyType::Ennard, EnemyVoiceConfig{{
         {"../assets/sounds/voicelines/Ennard/01.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/02.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/03.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/04.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/05.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/06.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/07.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/08.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/09.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/10.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/11.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/12.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/13.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/14.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/15.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/16.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/17.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/18.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/19.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/20.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
         {"../assets/sounds/voicelines/Ennard/21.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
    }}},
    {EnemyType::Balora, EnemyVoiceConfig{{{"../assets/sounds/voicelines/Balora/01.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/Balora/02.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/Balora/03.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS}}}},
    {EnemyType::FuntimeFreddy,
     EnemyVoiceConfig{{{"../assets/sounds/voicelines/FuntimeFreddy/01.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/02.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/03.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/04.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/05.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/06.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/07.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                       {"../assets/sounds/voicelines/FuntimeFreddy/08.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS}}}},
    {EnemyType::BidyBab, EnemyVoiceConfig{{{"../assets/sounds/voicelines/Bidybab/01.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/02.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/03.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/04.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/05.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/06.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                           {"../assets/sounds/voicelines/Bidybab/07.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS}}}},
    {EnemyType::BonBon, EnemyVoiceConfig{{{"../assets/sounds/voicelines/BonBon/01.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/BonBon/02.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/BonBon/03.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/BonBon/04.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/BonBon/05.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS},
                                          {"../assets/sounds/voicelines/BonBon/06.mp3", ENEMY_VOICE_DEFAULT_DELAY_SECONDS}}}},
};

constexpr float ENEMY_VELOCITY_EPSILON = 0.1;
constexpr auto ENEMY_SPRITE_SCALE = sf::Vector2f(0.15, 0.15);

constexpr float FUNTIME_FREDDY_MOVE_SPEED = 110.0f;

constexpr float ENEMY_ANIMATION_FRAME_DURATION = 0.18;

constexpr auto FUNTIME_FREDDY_FRAME_SIZE = sf::Vector2i(54, 90);
constexpr auto FUNTIME_FREDDY_SCALE = sf::Vector2f(0.5, 0.5);

constexpr auto BONBON_FRAME_SIZE = sf::Vector2i(46, 82);
constexpr auto BONBON_SCALE = sf::Vector2f(0.55, 0.55);

constexpr auto BALORA_FRAME_SIZE = sf::Vector2i(43, 88);
constexpr auto BALORA_SCALE = sf::Vector2f(0.6, 0.6);

constexpr auto ELECTROBAB_FRAME_SIZE = sf::Vector2i(196, 312);
constexpr auto ELECTROBAB_SCALE = sf::Vector2f(0.15, 0.15);

constexpr auto BIDYBAB_FRAME_SIZE = sf::Vector2i(44, 81);
constexpr auto BIDYBAB_SCALE = sf::Vector2f(0.55, 0.55);

constexpr auto FUNTIME_FOXY_FRAME_SIZE = sf::Vector2i(54, 94);
constexpr auto FUNTIME_FOXY_SCALE = sf::Vector2f(0.6, 0.6);

constexpr auto CIRCUS_BABY_FRAME_SIZE = sf::Vector2i(63, 88);
constexpr auto CIRCUS_BABY_SCALE = sf::Vector2f(0.6, 0.6);

constexpr auto ENNARD_END_VOICE_PATH = "../assets/sounds/voicelines/Ennard/end.mp3";
constexpr float ENNARD_VOICE_VOLUME = 100.f;
constexpr auto ENNARD_JUMPSCARE_TEXTURE = "../assets/png/EnnardJumpScare.png";
constexpr auto ENNARD_JUMPSCARE_SOUND = "../assets/sounds/Ennard Jumpscare Sound.mp3";
constexpr int ENNARD_START_AI = 5;
constexpr int ENNARD_SECOND_AI = 10;
constexpr int ENNARD_THIRD_AI = 15;
constexpr double ENNARD_SECOND_AI_SECONDS = 30.0;
constexpr double ENNARD_THIRD_AI_SECONDS = 90.0;
constexpr double ENNARD_AGGRESSIVE_SECONDS_REMAINING = 90.0;
constexpr std::size_t ENNARD_ELIZABETH_FIRST_LINE = 13;
constexpr int ENNARD_MAX_AI = 20;
constexpr float ENNARD_SOUNDLESS_MOVEMENT_PROBABILITY = 0.3;
constexpr float ENNARD_AGGRESSIVE_MOVEMENT_INTERVAL = 3;
constexpr float ENNARD_BASIC_MOVEMENT_INTERVAL = 5;

constexpr int ENNARD_MOVEMENT_CLIP_COUNT = 12;
constexpr auto ENNARD_MOVEMENT_FOLDER = "../assets/sounds/ennardMovements/";

constexpr float ENNARD_PAN_LEFT = -0.9f;
constexpr float ENNARD_PAN_CENTER = 0.f;
constexpr float ENNARD_PAN_RIGHT = 0.9f;


constexpr float ENNARD_VOLUME_START = 10.f;
constexpr float ENNARD_VOLUME_BRANCH = 25.f;
constexpr float ENNARD_VOLUME_APPROACH = 55.f;
constexpr float ENNARD_VOLUME_DOOR = 100.f;
