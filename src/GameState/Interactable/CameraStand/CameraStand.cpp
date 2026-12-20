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

void CameraStand::PowerOff()
{
    m_hasPower = false;
    m_isOpen = false;
}

bool CameraStand::CanInteract() const
{
    return m_hasPower;
}

void CameraStand::Interact(InteractionContext &)
{
    if (!CanInteract())
        return;

    m_isOpen = !m_isOpen;
}

sf::FloatRect CameraStand::GetBounds() const
{
    auto bounds = IInteractable::GetBounds();
    bounds.size.y = CAMERA_STAND_HEIGHT * TILE_SIZE;
    return bounds;
}
