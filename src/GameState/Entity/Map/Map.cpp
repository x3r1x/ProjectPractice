//
// Created by x3r1x on 10/20/26.
//

#include "Map.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <string_view>
#include <iostream>

#include "../../CollisionHandler/CollisionType.hpp"
#include "../../GameConstants.hpp"
#include "../../Interactable/Door/Door.hpp"
#include "../../Interactable/Key/Key.hpp"
#include "../../Interactable/Lever/Lever.hpp"
#include "../../Interactable/Note/Note.hpp"

// capital letter means that whatever lays inside that tile has been used
// . = empty space
// # = solid block
// p = platform
// n = note
// k = key
// s = special key
// l = left door
// r = right door
// v/V = lever off/on.
constexpr std::string_view TILE_ABBREVIATIONS = ".#pNsvVnkKlrLR";

Map::Map()
{
    ChangeRoom(Room::Main);
}

Room Map::GetRoom() const
{
    return m_room;
}

const std::vector<EnemySpawnInfo> &Map::GetEnemySpawns() const
{
    return m_enemySpawns;
}

void Map::ChangeToMainRoom()
{
    m_width = MAIN_ROOM_WIDTH;
    m_height = MAIN_ROOM_HEIGHT;

    // DOORS
    m_interactableObjects.push_back(std::make_unique<Door>(sf::Vector2i{9, 12}, Room::Electrical,
                                                           ELECTRICAL_SPAWN_POSITION, true));
    m_interactableObjects.push_back(std::make_unique<Door>(sf::Vector2i{2, 39}, Room::Ennard,
                                                           ENNARD_ROOM_SPAWN_POSITION, true));
    m_interactableObjects.push_back(std::make_unique<Door>(sf::Vector2i{16, 39}, Room::CircusBaby,
                                                           CIRCUS_BABY_SPAWN_POSITION, true));

    // NOTES
    // left at spawn
    m_interactableObjects.push_back(std::make_unique<Note>(sf::Vector2i{6, 39}, "NOTE 1\nHey!"));

    // right at spawn
    m_interactableObjects.push_back(std::make_unique<Note>(sf::Vector2i{13, 39}, "NOTE 2\nHello!"));

    // left near spawn
    m_interactableObjects.push_back(
        std::make_unique<Note>(sf::Vector2i{1, 36}, "NOTE 3\nGoodbye!"));

    // right near spawn
    m_interactableObjects.push_back(std::make_unique<Note>(sf::Vector2i{18, 36}, "NOTE 4\nBye!"));

    // funtime freddy room
    m_interactableObjects.push_back(std::make_unique<Note>(
        sf::Vector2i{5, 1}, "NOTE 5\nSay hello to Funtime Freddy,\nas well as his BonBon!"));

    // bidybab and electrobab room
    m_interactableObjects.push_back(std::make_unique<Note>(
        sf::Vector2i{14, 21}, "NOTE 6\nSay hello to Bidybab and\nElectrobab duo!"));

    // ANIMATRONICS
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::FuntimeFreddy, {2, 8}, sf::IntRect({1, 1}, {5, 9})});
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::BonBon, {1, 16}, sf::IntRect({1, 11}, {5, 6})});
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::ElecroBab, {16, 14}, sf::IntRect({14, 11}, {5, 7})});
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::BidyBab, {18, 21}, sf::IntRect({14, 18}, {5, 4})});
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::Balora, {9, 32}, sf::IntRect({5, 25}, {10, 9})});
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::FuntimeFoxy, {3, 35}, sf::IntRect({1, 35}, {18, 2})});
}

EnnardRoom *Map::GetEnnardRoom() const
{
    return m_ennardRoom.get();
}

void Map::ChangeToEnnardRoom()
{
    m_width = ENNARD_ROOM_WIDTH;
    m_height = ENNARD_ROOM_HEIGHT;
}

void Map::ChangeToCircusBabyRoom()
{
    m_width = CIRCUS_BABY_ROOM_WIDTH;
    m_height = CIRCUS_BABY_ROOM_HEIGHT;

    // DOORS
    m_interactableObjects.push_back(std::make_unique<Door>(
        sf::Vector2i{9, 14}, Room::Main, MAIN_ROOM_FROM_CIRCUS_SPAWN_POSITION, false));

    // NOTES
    m_interactableObjects.push_back(
        std::make_unique<Note>(sf::Vector2i{11, 3}, "NOTE 7\nSay hello to CIIIIIRCUS BABY!"));

    // BABY
    m_enemySpawns.push_back(
        EnemySpawnInfo{EnemyType::CircusBaby, {10, 6}, sf::IntRect({1, 1}, {18, 14})});
}

void Map::ChangeToElectricalRoom()
{
    m_width = ELECTRICAL_ROOM_WIDTH;
    m_height = ELECTRICAL_ROOM_HEIGHT;

    // DOORS
    m_interactableObjects.push_back(std::make_unique<Door>(
        sf::Vector2i{1, 8}, Room::Main, MAIN_ROOM_FROM_ELECTRICAL_SPAWN_POSITION, false));

    // NOTES
    m_interactableObjects.push_back(std::make_unique<Note>(
        sf::Vector2i{9, 2}, "NOTE 8\nSome secrets are gonna be \nrevealed here...\nIdk which ones, "
                            "so...\n\n\nCOMING SOON!"));
}

int Map::KeysMissingFor(const Room destination) const
{
    if (destination != Room::Ennard && destination != Room::Electrical)
    {
        return 0;
    }

    const char key = destination == Room::Ennard ? 'k' : 's';

    int missing = 0;

    for (const Room room : {Room::Main, Room::CircusBaby})
    {
        const auto &layout = m_rooms.at(room);
        missing += static_cast<int>(std::count(layout.begin(), layout.end(), key));
    }

    return missing;
}

bool Map::IsSecretLeverOn() const
{
    return m_rooms.at(Room::Electrical).find('V') != std::string::npos;
}

void Map::ReadRoom()
{
    const auto &structure = m_rooms.at(m_room);
    m_grid.assign(m_width * m_height, TileType::Empty);
    
    constexpr std::string_view markers = "awdm";
    std::map<char, sf::Vector2i> positions;

    for (int i = 0; i < m_width; i++)
    {
        for (int j = 0; j < m_height; j++)
        {
            const char symbol = structure[j * m_width + i];
            
            if (m_room == Room::Ennard && markers.find(symbol) != std::string_view::npos)
            {
                if (!positions.emplace(symbol, sf::Vector2i{i, j}).second)
                {
                    std::cout << "Duplicate Ennard room marker!" << std::endl;
                }
                
                continue;
            }

            const TileType type = GetTileType(symbol);
            m_grid[j * m_width + i] = type;

            if (type == TileType::Key || type == TileType::SpecialKey)
            {
                m_interactableObjects.push_back(
                    std::make_unique<Key>(sf::Vector2i{i, j}, type == TileType::SpecialKey));
            }
            else if (type == TileType::LeverOff || type == TileType::LeverOn)
            {
                m_interactableObjects.push_back(std::make_unique<Lever>(sf::Vector2i{i, j}));
            }
        }
    }

    if (m_room == Room::Ennard)
    {
        for (const char marker : markers)
        {
            if (positions.count(marker) == 0)
            { 
                std::cout << "Missing Ennard room marker!" << std::endl;
            }
        }
        m_ennardRoom = std::make_unique<EnnardRoom>(positions.at('a'), positions.at('w'),
                                                    positions.at('d'), positions.at('m'));
    }

    m_view.SetGrid(m_grid);
}

TileType Map::GetTileType(const char tileAbbreviation)
{
    for (size_t i = 0; i < TILE_ABBREVIATIONS.size(); i++)
    {
        if (TILE_ABBREVIATIONS[i] == tileAbbreviation)
        {
            return static_cast<TileType>(i);
        }
    }

    return TileType::Empty;
}

MapView &Map::GetView()
{
    return m_view;
}

void Map::SetInteraction(const bool canInteract)
{
    m_view.SetCanInteract(canInteract);
}

void Map::SetInteractingObject(const IInteractable &interactable)
{
    m_view.SetInteractionPosition(interactable.GetPromptPosition());
}

void Map::SetTile(const int worldX, const int worldY, const TileType type)
{
    if (worldX >= 0 && worldY >= 0 && worldX < m_width && worldY < m_height)
    {
        const int index = worldY * m_width + worldX;
        if (type == TileType::CollectedKey || type == TileType::LeverOn ||
            type == TileType::LeverOff)
            m_rooms.at(m_room)[index] = TILE_ABBREVIATIONS[static_cast<std::size_t>(type)];
        m_grid[index] = type;
        m_view.SetGrid(m_grid);
    }
}

TileType Map::GetTile(const float worldX, const float worldY) const
{
    if (worldX < 0 || worldY < 0 || worldY >= m_height * TILE_SIZE || worldX >= m_width * TILE_SIZE)
    {
        return TileType::Solid;
    }

    const int col = static_cast<int>(worldX / TILE_SIZE);
    const int row = static_cast<int>(worldY / TILE_SIZE);

    const int index = row * m_width + col;

    return m_grid[index];
}

void Map::ChangeRoom(const Room room)
{
    m_ennardRoom.reset();
    m_interactableObjects.clear();
    m_enemySpawns.clear();

    m_room = room;

    switch (room)
    {
    case Room::Main:
        ChangeToMainRoom();
        break;
    case Room::Ennard:
        ChangeToEnnardRoom();
        break;
    case Room::CircusBaby:
        ChangeToCircusBabyRoom();
        break;
    case Room::Electrical:
        ChangeToElectricalRoom();
        break;
    default:
        break;
    }

    m_view.SetSize(m_width, m_height);
    ReadRoom();
}

std::vector<sf::FloatRect> Map::GetNearbyCollidableTiles(const sf::FloatRect &bounds) const
{
    std::vector<sf::FloatRect> nearbyTiles;

    const int minCol = std::clamp(static_cast<int>(bounds.position.x / TILE_SIZE), 0, m_width - 1);
    const int maxCol = std::clamp(static_cast<int>((bounds.position.x + bounds.size.x) / TILE_SIZE),
                                  0, m_width - 1);
    const int minRow = std::clamp(static_cast<int>(bounds.position.y / TILE_SIZE), 0, m_height - 1);
    const int maxRow = std::clamp(static_cast<int>((bounds.position.y + bounds.size.y) / TILE_SIZE),
                                  0, m_height - 1);

    for (int r = minRow; r <= maxRow; r++)
    {
        for (int c = minCol; c <= maxCol; c++)
        {
            const CollisionType collisionType = GetCollisionType(m_grid[r * m_width + c]);

            if (collisionType == CollisionType::Bump)
            {
                nearbyTiles.emplace_back(sf::Vector2f(c * TILE_SIZE, r * TILE_SIZE),
                                         sf::Vector2f(TILE_SIZE, TILE_SIZE));
            }
        }
    }

    return nearbyTiles;
}

IInteractable *Map::GetInteractableAt(const sf::FloatRect &bounds) const
{
    IInteractable *nearest = nullptr;
    const auto consider = [&](IInteractable &object)
    {
        if (!object.CanInteract() || !bounds.findIntersection(object.GetBounds()))
            return;

        const auto center = bounds.getCenter();
        if (!nearest || (center - object.GetBounds().getCenter()).lengthSquared() <
                            (center - nearest->GetBounds().getCenter()).lengthSquared())
            nearest = &object;
    };

    for (const auto &object : m_interactableObjects)
    {
        consider(*object);
        if (nearest && !m_ennardRoom)
            return nearest;
    }
    if (m_ennardRoom)
    {
        for (auto &door : m_ennardRoom->GetDoors())
            consider(door);
        consider(m_ennardRoom->GetCameraStand());
    }
    return nearest;
}
