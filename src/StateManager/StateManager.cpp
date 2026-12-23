//
// Created by x3r1x on 11/3/26.
//

#include "./StateManager.hpp"

#include "../AppConstants.hpp"
#include "../GameLostState/GameLostState.hpp"
#include "../MenuState/Options/Options.hpp"
#include "../MenuState/Tutorial/Tutorial.hpp"
#include "../NewspaperState/NewspaperConstants.hpp"
#include "../NewspaperState/NewspaperState.hpp"

StateManager::StateManager()
    : m_window(sf::RenderWindow(sf::VideoMode::getDesktopMode(), APP_NAME, sf::State::Fullscreen))
{
    m_window.setKeyRepeatEnabled(false);

    if (m_menuTheme.openFromFile("../assets/ost/Main Menu Theme.mp3"))
    {
        m_menuTheme.setLooping(true);
        m_menuTheme.setSpatializationEnabled(false);
    }

    GoToMenu();
    ApplyStateChange();
}

AppState StateManager::GetState() const
{
    return m_state;
}

void StateManager::Draw()
{
    m_window.clear();

    m_stateObject->Draw();

    m_window.display();
}

void StateManager::HandleEvents(const sf::Event &event)
{
    const auto *key = event.getIf<sf::Event::KeyPressed>();

    if (key && key->code == sf::Keyboard::Key::Escape)
    {
        if (m_state == AppState::GamePlaying || m_state == AppState::GamePaused)
        {
            SetGamePaused(m_state == AppState::GamePlaying);
            return;
        }
    }

    m_stateObject->HandleEvent(event);
    ApplyStateChange();
}

void StateManager::Update(const float elapsedTime) const
{
    if (m_state == AppState::GamePaused)
    {
        return;
    }

    m_stateObject->Update(elapsedTime);
}

void StateManager::StartGame()
{
    m_pendingState = AppState::GamePlaying;
}

void StateManager::GoToMenu()
{
    m_pendingState = AppState::MainMenu;
}

void StateManager::ApplyStateChange()
{
    if (!m_pendingState)
    {
        return;
    }

    switch (*m_pendingState)
    {
    case AppState::MainMenu:
        m_stateObject = std::make_unique<MainMenu>(
            m_window, [this] { m_pendingState = AppState::Newspaper; },
            [this] { m_pendingState = AppState::Options; },
            [this] { m_pendingState = AppState::Tutorial; }, [this] { m_window.close(); m_menuTheme.stop(); });
        if (m_menuTheme.getDuration() > sf::Time::Zero &&
            m_menuTheme.getStatus() != sf::Music::Status::Playing)
        {
            m_menuTheme.play();
        }
        break;
    case AppState::Options:
        m_stateObject = std::make_unique<Options>(m_window, [this] { GoToMenu(); });
        break;
    case AppState::Tutorial:
        m_stateObject = std::make_unique<Tutorial>(m_window, [this] { GoToMenu(); });
        break;
    case AppState::Newspaper:
        m_menuTheme.stop();
        m_stateObject = std::make_unique<NewspaperState>(
            m_window, NewspaperConstants::GAME_START_SPRITE_PATH, NewspaperConstants::GAME_START_MUSIC_PATH,
            [this] { StartGame(); });
        break;
    case AppState::GameLost:
        m_stateObject = std::make_unique<GameLostState>(m_window, [this] { GoToMenu(); });
        break;
    case AppState::BadEnding:
        m_stateObject = std::make_unique<NewspaperState>(
            m_window, NewspaperConstants::BAD_ENDING_SPRITE_PATH, NewspaperConstants::BASIC_ENDING_MUSIC_PATH,
            [this] { GoToMenu(); });
        break;
    case AppState::GoodEnding:
        m_stateObject = std::make_unique<NewspaperState>(
            m_window, NewspaperConstants::GOOD_ENDING_SPRITE_PATH, NewspaperConstants::GOOD_ENDING_MUSIC_PATH,
            [this] { GoToMenu(); });
        break;
    case AppState::GamePlaying:
        m_stateObject = std::make_unique<Game>(
            m_window, [this] { SetGamePaused(false); }, [this] { GoToMenu(); },
            [this] { m_pendingState = AppState::GameLost; },
            [this](bool goodEnding) { m_pendingState = goodEnding ? AppState::GoodEnding : AppState::BadEnding; });
        break;
    default:
        return;
    }

    m_state = *m_pendingState;
    m_pendingState.reset();
    m_window.setView(m_window.getDefaultView());
}

void StateManager::SetGamePaused(const bool paused)
{
    if (m_state != AppState::GamePlaying && m_state != AppState::GamePaused)
    {
        return;
    }

    dynamic_cast<Game &>(*m_stateObject).SetAppPause(paused);
    m_state = paused ? AppState::GamePaused : AppState::GamePlaying;
}

void StateManager::Run()
{
    sf::Clock clock;

    while (m_window.isOpen())
    {
        while (const auto event = m_window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                m_window.close();
                break;
            }

            HandleEvents(*event);
        }

        const float elapsedTime = std::min(clock.restart().asSeconds(), 0.05f);

        Update(elapsedTime);
        ApplyStateChange();
        Draw();
    }
}
