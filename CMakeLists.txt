cmake_minimum_required(VERSION 3.16)
project(sfml-test)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 COMPONENTS Graphics REQUIRED)
find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(app src/main.cpp
        src/GameState/Audio/GameAudio.cpp
        src/GameState/Game/Game.cpp
        src/GameState/Game/Game.hpp
        src/GameState/Entity/Player/Player.cpp
        src/GameState/Entity/Player/Player.hpp
        src/GameState/Entity/Map/Map.cpp
        src/GameState/Entity/Map/Map.hpp
        src/GameState/GameConstants.hpp
        src/GameState/ViewModule/View/View.cpp
        src/GameState/ViewModule/SecurityCameraView/SecurityCameraView.cpp
        src/GameState/ViewModule/SecurityCameraView/SecurityCameraView.hpp
        src/GameState/ViewModule/SecurityCameraView/SecurityCameraConstants.hpp
        src/GameState/ViewModule/View/View.hpp
        src/GameState/ViewModule/IDrawable.hpp
        src/GameState/ViewModule/PlayerView/PlayerView.cpp
        src/GameState/ViewModule/PlayerView/PlayerView.hpp
        src/GameState/ViewModule/MapView/MapView.cpp
        src/GameState/ViewModule/MapView/MapView.hpp
        src/GameState/EventListener/EventListener.cpp
        src/GameState/EventListener/EventListener.hpp
        src/GameState/ViewModule/Hud/Hud.cpp
        src/GameState/ViewModule/Hud/Hud.hpp
        src/GameState/ViewModule/Camera/Camera.cpp
        src/GameState/ViewModule/Camera/Camera.hpp
        src/GameState/CollisionHandler/CollisionHandler.cpp
        src/GameState/CollisionHandler/CollisionHandler.hpp
        src/GameState/Entity/Map/TileType.hpp
        src/GameState/CollisionHandler/CollisionType.hpp
        src/GameState/Entity/Map/Room.hpp
        src/GameState/CollisionHandler/InteracctionData.hpp
        src/StateManager/StateManager.cpp
        src/StateManager/StateManager.hpp
        src/MenuState/MainMenu/MainMenu.cpp
        src/MenuState/MainMenu/MainMenu.hpp
        src/MenuState/Options/Options.cpp
        src/MenuState/Options/Options.hpp
        src/MenuState/Tutorial/Tutorial.cpp
        src/MenuState/Tutorial/Tutorial.hpp
        src/AppConstants.hpp
        src/IState.hpp
        src/MenuState/MainMenuConstants.hpp
        src/utils.hpp
        src/MenuState/MenuBackground/MenuBackground.cpp
        src/MenuState/MenuBackground/MenuBackground.hpp
        src/NewspaperState/NewspaperState.cpp
        src/NewspaperState/NewspaperState.hpp
        src/NewspaperState/NewspaperConstants.hpp
        src/GameState/Interactable/IInteractable.h
        src/GameState/Interactable/Door/Door.cpp
        src/GameState/Interactable/Door/Door.hpp
        src/GameState/Interactable/Key/Key.cpp
        src/GameState/Interactable/Key/Key.hpp
        src/GameState/Interactable/Lever/Lever.cpp
        src/GameState/Interactable/Lever/Lever.hpp
        src/GameState/Interactable/Note/Note.cpp
        src/GameState/Interactable/Note/Note.hpp
        src/GameState/ViewModule/JumpScare/JumpScare.cpp
        src/GameState/ViewModule/JumpScare/JumpScare.hpp
        src/GameState/Entity/Enemy/Enemy/Enemy.cpp
        src/GameState/Entity/Enemy/Enemy/Enemy.hpp
        src/GameState/Entity/Enemy/EnemyType.hpp
        src/GameState/ViewModule/EnemyView/EnemyView.cpp
        src/GameState/ViewModule/EnemyView/EnemyView.hpp
        src/GameState/Entity/Enemy/EnemyFactory/EnemyFactory.cpp
        src/GameState/Entity/Enemy/EnemyFactory/EnemyFactory.hpp
        src/GameLostState/GameLostState.cpp
        src/GameLostState/GameLostState.hpp
        src/GameLostState/GameLostConstants.hpp
        src/GameState/Entity/Enemy/Enemies/Enemies.cpp
        src/GameState/Entity/Enemy/Enemies/Enemies.hpp
        src/GameState/Entity/Enemy/EnemyConstants.hpp
        src/GameState/ViewModule/FogOfWar/FogOfWar.cpp
        src/GameState/ViewModule/FogOfWar/FogOfWar.hpp
        src/GameState/ViewModule/EntityAnimator/EntityAnimator.cpp
        src/GameState/ViewModule/EntityAnimator/EntityAnimator.hpp
        src/GameState/Entity/Enemy/Ennard/Ennard.cpp
        src/GameState/Entity/Enemy/Ennard/Ennard.hpp
        src/GameState/Entity/Enemy/Ennard/EnnardConfig.hpp
        src/GameState/Interactable/MetalDoor/MetalDoor.cpp
        src/GameState/Interactable/MetalDoor/MetalDoor.hpp
        src/GameState/Interactable/CameraStand/CameraStand.hpp
        src/GameState/Interactable/CameraStand/CameraStand.cpp
        src/GameState/Entity/Map/EnnardRoom/EnnardRoom.cpp
        src/GameState/Entity/Map/EnnardRoom/EnnardRoom.hpp
)
target_link_libraries(app PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
        SFML::Audio
)

