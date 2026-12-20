//
// Created by x3r1x on 12/13/26.
//

#pragma once

#include "../IInteractable.h"

class CameraStand : public IInteractable
{
    bool m_hasPower = true;
    bool m_isOpen = false;

public:
    explicit CameraStand(sf::Vector2i position);
    bool IsOpen() const;
    void PowerOff();
    bool CanInteract() const override;
    void Interact(InteractionContext &context) override;
    sf::FloatRect GetBounds() const override;
};
