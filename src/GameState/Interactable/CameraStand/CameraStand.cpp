//
// Created by x3r1x on 12/13/26.
//

#include "CameraStand.hpp"

CameraStand::CameraStand(sf::Vector2i position) : IInteractable(position)
{
}

bool CameraStand::IsOpen() const
{
    return m_isOpen;
}

bool CameraStand::CanInteract() const
{
    return true;
}

void CameraStand::Interact(InteractionContext &)
{
    m_isOpen = !m_isOpen;
}

sf::FloatRect CameraStand::GetBounds() const
{
    auto bounds = IInteractable::GetBounds();
    bounds.size.y = CAMERA_STAND_HEIGHT * TILE_SIZE;
    return bounds;
}
