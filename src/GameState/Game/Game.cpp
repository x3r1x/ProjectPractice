//
// Created by x3r1x on 10/20/26.
//

#include "Game.hpp"

#include <iostream>
#include <utility>

#include <SFML/Window/Mouse.hpp>

#include "../Entity/Enemy/EnemyFactory/EnemyFactory.hpp"

Game::Game(sf::RenderWindow &window, std::function<void()> onContinueGame,
           std::function<void()> onExitGame, std::function<void()> onPlayerDeath,
           std::function<void()> onGameEnd)
    : m_view(window, m_map.GetView(), m_player, m_map),
      m_collisionHandler(m_player, m_enemies, m_map, m_view, m_audio),
      m_currentRoom(m_map.GetRoom()),
      m_onContinueGame(std::move(onContinueGame)), m_onExitGame(std::move(onExitGame)),
      m_onPlayerDeath(std::move(onPlayerDeath)), m_onGameEnd(std::move(onGameEnd))
{
    SpawnEnemiesForCurrentRoom();

    if (m_music.openFromFile("../assets/ost/Night Theme.mp3"))
    {
        m_music.setSpatializationEnabled(false);
        m_music.setLooping(true);
        m_music.play();
    }
}

void Game::SpawnEnemiesForCurrentRoom()
{
    m_audio.StopVoices();
    m_enemies.clear();
    m_ennardRoom.reset();
    m_ennardJumpScare.reset();
    if (m_currentRoom == Room::Ennard)
    {
        m_ennardRoom = std::make_unique<EnnardRoom>();
        m_ennardJumpScare = std::make_unique<JumpScare>(
            ENNARD_JUMPSCARE_TEXTURE, ENNARD_JUMPSCARE_SOUND, m_view.GetWindow().getSize(), m_onPlayerDeath);
    }

    for (const auto &spawn : m_map.GetEnemySpawns())
    {
        const sf::Vector2f worldPos{(spawn.spawnTile.x + 0.5f) * TILE_SIZE,
                                    (spawn.spawnTile.y + 0.5f) * TILE_SIZE};

        if (auto enemy = EnemyFactory::Create(spawn.type, worldPos, spawn.zoneTiles,
                                              m_onPlayerDeath, m_view.GetWindow().getSize()))
        {
            m_enemies.push_back(std::move(enemy));
        }
    }
}

void Game::SetAppPause(const bool isPaused)
{
    m_isAppPaused = isPaused;
    m_audio.SetPaused(m_isAppPaused || m_isNoteOpen);
}

void Game::HandleEvent(const sf::Event &event)
{
    if (m_isAppPaused)
    {
        if (m_view.IsExitClicked(event))
        {
            m_onExitGame();
        }

        if (m_view.IsContinueClicked(event))
        {
            m_onContinueGame();
        }
        return;
    }

    if (m_activeJumpScare)
        return;

    if (m_ennardRoom && m_map.GetRoom() == Room::Ennard && !m_isNoteOpen)
    {
        if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        {
            DoorSide side = DoorSide::NoDoor;
            switch (key->code)
            {
            case sf::Keyboard::Key::Num1: side = DoorSide::Left; break;
            case sf::Keyboard::Key::Num2: side = DoorSide::Front; break;
            case sf::Keyboard::Key::Num3: side = DoorSide::Right; break;
            default: break;
            }
            if (side != DoorSide::NoDoor)
            {
                m_ennardRoom->ToggleDoor(side, m_audio);
                return;
            }
        }
    }

    EventListener::HandleEvents(event, m_collisionHandler, m_isNoteOpen, m_currentNoteText);

    if (m_map.GetRoom() != m_currentRoom)
    {
        m_audio.StopVoices();
    }
    m_audio.SetPaused(m_isAppPaused || m_isNoteOpen);
    m_view.SetIsShowingNote(m_isNoteOpen);
    m_view.SetNoteText(m_currentNoteText);
}

void Game::Update(const float deltaTime)
{
    if (m_activeJumpScare != nullptr)
    {
        m_activeJumpScare->Update(deltaTime);
        return;
    }

    if (m_map.GetRoom() != m_currentRoom)
    {
        m_currentRoom = m_map.GetRoom();
        SpawnEnemiesForCurrentRoom();
    }

    if (m_isNoteOpen)
    {
        return;
    }

    if (m_ennardRoom)
    {
        m_ennardRoom->Update(deltaTime, m_audio);
        if (m_ennardRoom->HasEnteredRoom())
        {
            m_audio.StopVoices();
            m_activeJumpScare = m_ennardJumpScare.get();
            m_activeJumpScare->Play();
            return;
        }
    }

    EventListener::HandleInput(m_player, deltaTime);
    m_collisionHandler.HandlePlayerMapCollision();

    const EnemyContext context{m_player.GetPosition(), m_player.GetVelocity()};
    for (auto &enemy : m_enemies)
    {
        enemy->Update(context, deltaTime);
    }
    m_collisionHandler.HandleEnemiesMapCollision();

    if (Enemy *caughtBy = m_collisionHandler.GetCollidingEnemy())
    {
        m_audio.StopVoices();
        GameAudio::SetListenerPosition(m_player.GetPosition());
        m_activeJumpScare = &caughtBy->GetJumpScare();
        m_activeJumpScare->Play();
        return;
    }

    GameAudio::SetListenerPosition(m_player.GetPosition());
    for (auto &enemy : m_enemies)
    {
        enemy->UpdateVoice(m_audio, deltaTime);
    }

    const bool isFlashlightOn = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    if (isFlashlightOn != m_isFlashlightOn)
    {
        m_isFlashlightOn = isFlashlightOn;
        m_audio.PlayEffect(GameSound::Flashlight);
    }

    m_view.UpdateCamera(m_player.GetPosition(), m_isFlashlightOn);
}

void Game::Draw()
{
    m_view.DrawObjects();
    if (m_ennardRoom)
        m_view.DrawMetalDoors(m_ennardRoom->GetDoors(), m_ennardRoom->GetThreatenedDoor());
    m_view.DrawFogAndEntities(m_player, m_enemies);
    m_view.DrawHud();
    if (m_ennardRoom)
        m_view.DrawDoorStatus(m_ennardRoom->GetDoors());

    if (m_isAppPaused)
    {
        m_view.DrawPauseMenu();
    }

    if (m_activeJumpScare != nullptr && m_activeJumpScare->IsPlaying())
    {
        m_activeJumpScare->Draw(m_view.GetWindow());
    }
}