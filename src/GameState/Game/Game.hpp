//
// Created by x3r1x on 10/20/26.
//

#ifndef SFML_TEST_GAME_H
#define SFML_TEST_GAME_H
#pragma once
#include <functional>
#include <memory>

#include <SFML/Audio/Music.hpp>

#include "../../IState.hpp"
#include "../Audio/GameAudio.hpp"
#include "../Entity/Map/EnnardRoom/EnnardRoom.hpp"
#include "../CollisionHandler/CollisionHandler.hpp"
#include "../Entity/Map/Map.hpp"
#include "../Entity/Player/Player.hpp"
#include "../EventListener/EventListener.hpp"
#include "../ViewModule/View/View.hpp"
#include "../ViewModule/SecurityCameraView/SecurityCameraView.hpp"

class Game : public IState
{
    Player m_player;
    Map m_map;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    GameAudio m_audio;
    std::unique_ptr<SecurityCameraView> m_monitor;
    std::unique_ptr<JumpScare> m_ennardJumpScare;
    View m_view;
    CollisionHandler m_collisionHandler;

    double m_explorationElapsed = 0.0;
    Room m_currentRoom = Room::Main;
    JumpScare *m_activeJumpScare = nullptr;

    std::function<void()> m_onContinueGame;
    std::function<void()> m_onExitGame;
    std::function<void()> m_onPlayerDeath;
    std::function<void(bool)> m_onGameEnd;

    bool m_isFlashlightOn = false;
    bool m_isNoteOpen = false;
    bool m_isAppPaused = false;
    std::string m_currentNoteText;

    sf::Music m_music;
    void PlayRoomMusic();
    void SpawnEnemiesForCurrentRoom();
public:
    explicit Game(sf::RenderWindow &window, std::function<void()> onContinueGame,
                  std::function<void()> onExitGame, std::function<void()> onPlayerDeath, std::function<void(bool)> onGameEnd);

    void SetAppPause(bool isPaused);

    void HandleEvent(const sf::Event &event) override;
    void Update(float deltaTime) override;
    void Draw() override;
};

#endif // SFML_TEST_GAME_H
