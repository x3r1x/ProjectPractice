//
// Created by gleb.ryzhov on 11/11/26.
//

#include "Key.hpp"
#include "../../Audio/GameAudio.hpp"
#include "../../Entity/Map/Map.hpp"
#include "../../Entity/Map/TileType.hpp"
#include "../../Entity/Player/Player.hpp"

Key::Key(const sf::Vector2i position, const bool isSpecial)
    : IInteractable(position), m_isSpecial(isSpecial)
{
}

void Key::Interact(InteractionContext &context)
{
    if (!CanInteract())
    {
        return;
    }

    m_isCollected = true;

    const sf::Vector2i position = GetPosition();
    context.map.SetTile(position.x, position.y, TileType::CollectedKey);
    context.player.AddKey();
    context.audio.PlayEffect(m_isSpecial ? GameSound::SpecialKey : GameSound::Keys);
}

bool Key::CanInteract() const
{
    return !m_isCollected;
}
