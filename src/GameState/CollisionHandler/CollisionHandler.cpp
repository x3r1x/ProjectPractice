//
// Created by x3r1x on 10/21/26.
//

#include "CollisionHandler.hpp"

#include <algorithm>
#include <cmath>

#include "../Entity/Player/Player.hpp"
#include "../GameConstants.hpp"
#include "../ViewModule/View/View.hpp"
#include "CollisionType.hpp"

using namespace std;

CollisionHandler::CollisionHandler(Player &player, std::vector<std::unique_ptr<Enemy>> &enemies,
                                   Map &map, View &view, GameAudio &audio)
    : m_player(player), m_enemies(enemies), m_map(map), m_view(view), m_audio(audio)
{
}

void CollisionHandler::HandleEnemiesMapCollision() const
{
    for (auto &enemy : m_enemies)
    {
        const auto collidableTiles = m_map.GetNearbyCollidableTiles(enemy->GetBounds());
        HandleEnemyMapCollisionByX(*enemy, collidableTiles);
        HandleEnemyMapCollisionByY(*enemy, collidableTiles);
        enemy->ClampToZone();
    }
}

Enemy *CollisionHandler::GetCollidingEnemy() const
{
    const sf::FloatRect playerBounds = m_player.GetView().GetBounds();

    for (const auto &enemy : m_enemies)
    {
        if (playerBounds.findIntersection(enemy->GetBounds()))
        {
            return enemy.get();
        }
    }

    return nullptr;
}

void CollisionHandler::HandleEnemyMapCollisionByX(
    Enemy &enemy, const std::vector<sf::FloatRect> &collidableTiles) const
{
    sf::FloatRect bounds = enemy.GetBounds();
    const sf::Vector2f position = enemy.GetPosition();
    const sf::Vector2f velocity = enemy.GetVelocity();

    bounds.position.y += EPSILON * 5000;
    bounds.size.y -= EPSILON * 10000;

    for (const auto &tileRect : collidableTiles)
    {
        const auto tileType = m_map.GetTile(tileRect.position.x, tileRect.position.y);
        const auto collisionType = GetCollisionType(tileType);

        if (bounds.findIntersection(tileRect) && collisionType == CollisionType::Bump &&
            tileType == TileType::Solid)
        {
            if (velocity.x > 0)
            {
                enemy.SetPosition({tileRect.position.x - bounds.size.x / 2 - EPSILON, position.y});
                enemy.SetVelocity({0, velocity.y});
                enemy.CollideWithWall(true);
            }
            else if (velocity.x < 0)
            {
                enemy.SetPosition(
                    {tileRect.position.x + tileRect.size.x + bounds.size.x / 2 + EPSILON,
                     position.y});
                enemy.SetVelocity({0, velocity.y});
                enemy.CollideWithWall(false);
            }
            break;
        }
    }
}

void CollisionHandler::HandleEnemyMapCollisionByY(
    Enemy &enemy, const std::vector<sf::FloatRect> &collidableTiles) const
{
    enemy.SetGround(false);
    sf::FloatRect bounds = enemy.GetBounds();
    const auto velocity = enemy.GetVelocity();
    const auto position = enemy.GetPosition();

    bounds.position.x += EPSILON * 5000;
    bounds.size.x -= EPSILON * 10000;

    for (const auto &tileRect : collidableTiles)
    {
        const auto tileType = m_map.GetTile(tileRect.position.x, tileRect.position.y);
        const auto collisionType = GetCollisionType(tileType);

        if (bounds.findIntersection(tileRect) && collisionType == CollisionType::Bump &&
            !(tileType == TileType::Platform && velocity.y <= 0))
        {
            if (velocity.y > 0)
            {
                enemy.SetPosition({position.x, tileRect.position.y - bounds.size.y / 2 - EPSILON});
                enemy.SetGround(true);
            }
            else if (velocity.y < 0)
            {
                enemy.SetPosition({position.x, tileRect.position.y + tileRect.size.y +
                                                   bounds.size.y / 2 + EPSILON});
            }

            enemy.SetVelocity({velocity.x, 0});
            break;
        }
    }
}

void CollisionHandler::HandlePlayerMapInteraction()
{
    sf::FloatRect bounds = m_player.GetView().GetBounds();

    bounds.position.x -= INTERACTION_DISTANCE;
    bounds.position.y -= INTERACTION_DISTANCE;
    bounds.size.x += INTERACTION_DISTANCE * 2;
    bounds.size.y += INTERACTION_DISTANCE * 2;

    m_currentInteractable = m_map.GetInteractableAt(bounds);

    if (m_currentInteractable != nullptr)
    {
        m_map.SetInteraction(true);
        m_map.SetInteractingObject(*m_currentInteractable);
    }
    else
    {
        m_map.SetInteraction(false);
    }
}

void CollisionHandler::HandlePlayerMapCollision(const sf::Vector2f previousPosition)
{
    auto position = m_player.GetPosition();
    auto velocity = m_player.GetVelocity();
    const auto half = m_player.GetView().GetBounds().size / 2.f;
    const auto delta = position - previousPosition;
    const sf::Vector2f margin{EPSILON * 2, EPSILON * 2};
    const sf::Vector2f start{std::min(previousPosition.x, position.x),
                             std::min(previousPosition.y, position.y)};
    const sf::Vector2f travel{std::abs(delta.x), std::abs(delta.y)};
    const auto tiles = m_map.GetNearbyCollidableTiles(
        {start - half - margin, (half + margin) * 2.f + travel});

    // Resolve walls at the old height so a landing cannot become a side impact.
    for (const auto &tile : tiles)
    {
        const auto end = tile.position + tile.size;
        if (previousPosition.y + half.y <= tile.position.y ||
            previousPosition.y - half.y >= end.y ||
            m_map.GetTile(tile.position.x, tile.position.y) != TileType::Solid)
            continue;

        if (previousPosition.x + half.x <= tile.position.x && position.x + half.x >= tile.position.x)
        {
            position.x = tile.position.x - half.x - EPSILON;
            velocity.x = 0.f;
        }
        else if (previousPosition.x - half.x >= end.x && position.x - half.x <= end.x)
        {
            position.x = end.x + half.x + EPSILON;
            velocity.x = 0.f;
        }
    }

    bool grounded = false;
    for (const auto &tile : tiles)
    {
        const auto end = tile.position + tile.size;
        if (position.x + half.x <= tile.position.x || position.x - half.x >= end.x)
            continue;

        // One-way platforms support the player only when approached from above.
        if (delta.y >= 0.f && previousPosition.y + half.y <= tile.position.y &&
            position.y + half.y + margin.y >= tile.position.y)
        {
            position.y = tile.position.y - half.y - EPSILON;
            velocity.y = 0.f;
            grounded = true;
        }
        else if (delta.y < 0.f && previousPosition.y - half.y >= end.y &&
                 position.y - half.y <= end.y &&
                 m_map.GetTile(tile.position.x, tile.position.y) == TileType::Solid)
        {
            position.y = end.y + half.y + EPSILON;
            velocity.y = 0.f;
        }
    }

    m_player.SetPosition(position);
    m_player.SetVelocity(velocity);
    m_player.SetGround(grounded);
    HandlePlayerMapInteraction();
}

void CollisionHandler::Interact(bool &isNoteOpen, std::string &noteText)
{
    if (m_currentInteractable == nullptr || !m_currentInteractable->CanInteract())
    {
        return;
    }

    const Room previousRoom = m_map.GetRoom();
    InteractionContext context{m_player, m_map, m_view, m_audio, isNoteOpen, noteText};
    m_currentInteractable->Interact(context);

    if (m_map.GetRoom() != previousRoom || !m_currentInteractable->CanInteract())
    {
        m_currentInteractable = nullptr;
        m_map.SetInteraction(false);
    }
}
