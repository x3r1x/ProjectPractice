//
// Created by x3r1x on 12/13/26.
//

#include "MetalDoor.hpp"

#include "../../Audio/GameAudio.hpp"

MetalDoor::MetalDoor(DoorSide side, sf::Vector2i position) : IInteractable(position), m_side(side)
{
}

bool MetalDoor::CanInteract() const
{
    return true;
}

void MetalDoor::Interact(InteractionContext &context)
{
    SetIsClosed(!m_isClosed);
    context.audio.PlayEffect(GameSound::MetalDoor);
}

sf::FloatRect MetalDoor::GetBounds() const
{
    auto bounds = IInteractable::GetBounds();
    bounds.size.y = METAL_DOOR_HEIGHT * TILE_SIZE;
    return bounds;
}


bool MetalDoor::GetIsClosed() const
{
    return m_isClosed;
}

void MetalDoor::SetIsClosed(const bool isClosed)
{
    m_isClosed = isClosed;
}

DoorSide MetalDoor::GetDoorSide() const
{
    return m_side;
}
