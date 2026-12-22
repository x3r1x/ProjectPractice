//
// Created by x3r1x on 11/18/26.
//

#include "Enemies.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "../../../GameConstants.hpp"
#include "../EnemyConstants.hpp"

FuntimeFreddy::FuntimeFreddy(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
                             std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::FuntimeFreddy, spawnPosition, zoneTiles, "../assets/png/Funtime Freddy.png", FUNTIME_FREDDY_FRAME_SIZE,
            FUNTIME_FREDDY_SCALE, "../assets/sounds/Funtime Freddy Jumpscare Sound.mp3",
            std::move(onJumpScareEnd), "../assets/png/FuntimeFreddyJumpScare.png", windowSize,
            FUNTIME_FREDDY_MOVE_SPEED, true, ENEMY_ANIMATION_FRAME_DURATION)
{
}

void FuntimeFreddy::UpdateBehavior(const EnemyContext &context, float)
{
    if (IsPlayerInZone(context.playerPosition) &&
        std::abs(context.playerPosition.y - m_position.y) < 70.f)
    {
        m_velocity.x = context.playerPosition.x >= m_position.x ? m_moveSpeed : -m_moveSpeed;
        return;
    }

    m_velocity.x = m_facingRight ? 65.f : -65.f;
}

BonBon::BonBon(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
               std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::BonBon, spawnPosition, zoneTiles, "../assets/png/Bon Bon.png", BONBON_FRAME_SIZE, BONBON_SCALE,
            "../assets/sounds/Balora Jumpscare Sound.mp3", std::move(onJumpScareEnd),
            "../assets/png/BonBonJumpScare.png", windowSize, FUNTIME_FREDDY_MOVE_SPEED, true,
            ENEMY_ANIMATION_FRAME_DURATION)
{
}

void BonBon::UpdateBehavior(const EnemyContext &context, const float deltaTime)
{
    const auto zone = GetZoneWorldBounds();
    const float center = zone.getCenter().x;
    const float blockTop = zone.position.y + zone.size.y - 2.f * TILE_SIZE;
    const auto bounds = GetBounds();
    const float feet = bounds.position.y + bounds.size.y;
    const float dx = center - m_position.x;

    switch (m_phase)
    {
    case Phase::Waiting:
        m_velocity.x = 0.f;
        if (!IsPlayerInZone(context.playerPosition) || context.playerPosition.y < blockTop - TILE_SIZE)
        {
            m_timer = 1.5f;
            return;
        }
        m_timer -= deltaTime;
        if (m_timer <= 0.f && m_isGrounded)
        {
            m_phase = Phase::Jumping;
            m_useGravity = false;
            m_isGrounded = false;
        }
        break;

    case Phase::Jumping:
    {
        const float rise = std::max(0.f, feet - blockTop + EPSILON);
        const float edge = (TILE_SIZE + bounds.size.x) / 2.f + 1.f;
        const float travel = rise > EPSILON ? dx - std::copysign(edge, dx) : dx;
        if (deltaTime > 0.f)
        {
            m_velocity.x = std::clamp(travel / deltaTime, -165.f, 165.f);
            m_velocity.y = -std::min(rise / deltaTime, std::sqrt(2.f * PLAYER_GRAVITY * rise));
        }
        if (rise <= EPSILON && std::abs(dx) < 1.f)
        {
            m_useGravity = true;
            m_phase = Phase::OnBlock;
            m_timer = 0.9f;
            m_exitDirection = context.playerPosition.x < center ? 1.f : -1.f;
            m_facingRight = m_exitDirection > 0.f;
        }
        break;
    }

    case Phase::OnBlock:
        m_velocity.x = 0.f;
        m_timer -= deltaTime;
        if (m_timer <= 0.f)
            m_phase = Phase::Leaving;
        break;

    case Phase::Leaving:
        m_velocity.x = m_exitDirection * 125.f;
        if (m_isGrounded && feet > blockTop + TILE_SIZE)
        {
            m_velocity.x = 0.f;
            m_phase = Phase::Waiting;
            m_timer = 3.f;
        }
        break;
    }
}

Balora::Balora(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
               std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::Balora, spawnPosition, zoneTiles, "../assets/png/Balora.png", BALORA_FRAME_SIZE, BALORA_SCALE,
            "../assets/sounds/Balora Jumpscare Sound.mp3", std::move(onJumpScareEnd),
            "../assets/png/BaloraJumpScare.png", windowSize, FUNTIME_FREDDY_MOVE_SPEED, true,
            ENEMY_ANIMATION_FRAME_DURATION)
{
}

void Balora::UpdateBehavior(const EnemyContext &context, float)
{
    const bool playerSprinting = std::abs(context.playerVelocity.x) > PLAYER_MAX_SPEED + 10;

    if (IsPlayerInZone(context.playerPosition) && playerSprinting)
    {
        const float direction = (context.playerPosition.x >= m_position.x) ? 1 : -1;
        m_velocity.x = direction * (m_moveSpeed * 2.2f);
    }
    else
    {
        m_velocity.x = (m_facingRight ? 1.0f : -1.0f) * m_moveSpeed;
    }
}

ElecroBab::ElecroBab(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
                     std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::ElecroBab, spawnPosition, zoneTiles, "../assets/png/Electrobab.png", ELECTROBAB_FRAME_SIZE,
            ELECTROBAB_SCALE, "../assets/sounds/Bidybab Jumpscare Sound.mp3",
            std::move(onJumpScareEnd), "../assets/png/ElectroBabJumpScare.png", windowSize,
            FUNTIME_FREDDY_MOVE_SPEED, false, ENEMY_ANIMATION_FRAME_DURATION)
{
}

void ElecroBab::CollideWithWall(const bool hitRightWall)
{
    Enemy::CollideWithWall(hitRightWall);
    m_pauseRemaining = 3.5f;
    m_charged = false;
    m_view.SetTint(sf::Color::White);
}

void ElecroBab::UpdateBehavior(const EnemyContext &context, const float deltaTime)
{
    constexpr float warningTime = 1.f;
    if (m_pauseRemaining > 0.f)
    {
        if (m_pauseRemaining > warningTime && m_pauseRemaining - deltaTime <= warningTime)
            m_charged = IsPlayerInZone(context.playerPosition);

        m_pauseRemaining -= deltaTime;
        m_velocity.x = 0.f;
        if (m_charged)
        {
            const bool flash = std::fmod(m_pauseRemaining, 0.25f) > 0.125f;
            m_view.SetTint(flash ? sf::Color(255, 170, 30) : sf::Color::White);
        }
        return;
    }

    const float speed = m_charged ? 180.f : 75.f;
    m_velocity.x = m_facingRight ? speed : -speed;
}


BidyBab::BidyBab(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
                 std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::BidyBab, spawnPosition, zoneTiles, "../assets/png/Bidybab.png", BIDYBAB_FRAME_SIZE,
            BIDYBAB_SCALE, "../assets/sounds/Bidybab Jumpscare Sound.mp3",
            std::move(onJumpScareEnd), "../assets/png/BidyBabJumpScare.png", windowSize,
            FUNTIME_FREDDY_MOVE_SPEED, true, ENEMY_ANIMATION_FRAME_DURATION)
{
}

void BidyBab::UpdateBehavior(const EnemyContext &context, float)
{
    if (!IsPlayerInZone(context.playerPosition) ||
        std::abs(context.playerPosition.y - m_position.y) > TILE_SIZE)
    {
        m_velocity.x = m_facingRight ? 45.f : -45.f;
        return;
    }

    const float dx = context.playerPosition.x - m_position.x;
    const bool playerMovingTowardsMe =
        (dx > 0 && context.playerVelocity.x < -10) || (dx < 0 && context.playerVelocity.x > 10);

    if (playerMovingTowardsMe)
    {
        m_velocity.x = 0;
    }
    else
    {
        const float direction = dx >= 0 ? 1 : -1;
        m_velocity.x = direction * 75.f;
    }
}

FuntimeFoxy::FuntimeFoxy(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
                         std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::FuntimeFoxy, spawnPosition, zoneTiles, "../assets/png/Funtime Foxy.png", FUNTIME_FOXY_FRAME_SIZE,
            FUNTIME_FOXY_SCALE, "../assets/sounds/Funtime Foxy Jumpscare Sound.mp3",
            std::move(onJumpScareEnd), "../assets/png/FuntimeFoxyJumpScare.png", windowSize,
            FUNTIME_FREDDY_MOVE_SPEED, true, ENEMY_ANIMATION_FRAME_DURATION)
{
}

void FuntimeFoxy::UpdateBehavior(const EnemyContext &context, const float deltaTime)
{
    if (!IsPlayerInZone(context.playerPosition))
    {
        m_isDashing = false;
        m_stateTimer = 1.2f;
        m_velocity.x = (m_facingRight ? 1.0f : -1.0f) * 55.f;
        return;
    }

    m_stateTimer -= deltaTime;

    if (!m_isDashing)
    {
        m_velocity.x = 0;
        m_facingRight = (context.playerPosition.x >= m_position.x);

        if (m_stateTimer <= 0)
        {
            m_isDashing = true;
            m_dashDirection = m_facingRight ? 1 : -1;
            m_stateTimer = 0.55f;
        }
    }
    else
    {
        m_velocity.x = m_dashDirection * 190.f;
        if (m_stateTimer <= 0)
        {
            m_isDashing = false;
            m_stateTimer = 2.f;
            m_velocity.x = 0.f;
        }
    }
}

// TODO: add jumpscare
CircusBaby::CircusBaby(const sf::Vector2f spawnPosition, const sf::IntRect zoneTiles,
                       std::function<void()> onJumpScareEnd, const sf::Vector2u windowSize)
    : Enemy(EnemyType::CircusBaby, spawnPosition, zoneTiles, "../assets/png/Circus Baby.png", CIRCUS_BABY_FRAME_SIZE,
            CIRCUS_BABY_SCALE, "../assets/sounds/Circus Baby Jumpscare Sound.mp3",
            std::move(onJumpScareEnd), "../assets/png/FuntimeFreddyJumpScare.png", windowSize,
            FUNTIME_FREDDY_MOVE_SPEED, true, ENEMY_ANIMATION_FRAME_DURATION)
{
}

void CircusBaby::UpdateBehavior(const EnemyContext &, const float deltaTime)
{
    const float center = GetZoneWorldBounds().getCenter().x;
    const float direction = m_headingRight ? 1.f : -1.f;
    const float progress = direction * (m_position.x - center);

    if (m_waitRemaining > 0.f)
    {
        m_waitRemaining -= deltaTime;
        return;
    }
    
    if (!m_isGrounded)
    {
        return;
    }

    if (progress > 3.f * TILE_SIZE)
    {
        m_velocity.x = 0.f;
        m_headingRight = !m_headingRight;
        m_facingRight = m_headingRight;
        m_waitRemaining = 2.5f;
    }
    else if (progress < -3.f * TILE_SIZE)
    {
        m_velocity = {direction * 230.f, -390.f};
        m_isGrounded = false;
    }
    else if (progress >= TILE_SIZE)
    {
        m_velocity = {direction * 285.f, -240.f};
        m_isGrounded = false;
    }
    else
    {
        m_velocity.x = direction * 95.f;
    }
}
