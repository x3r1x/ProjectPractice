//
// Created by x3r1x on 12/13/26.
//

#ifndef SFML_TEST_METALDOOR_HPP
#define SFML_TEST_METALDOOR_HPP
#include <cstdint>
#include "../IInteractable.h"

enum class DoorSide: uint8_t
{
    Left = 0,
    Front = 1,
    Right = 2,
    NoDoor
};

class MetalDoor : public IInteractable
{
    bool m_hasPower = true;
    bool m_isClosed = false;
    DoorSide m_side;

public:
    MetalDoor(DoorSide side, sf::Vector2i position);
    void PowerOff();
    bool CanInteract() const override;
    void Interact(InteractionContext &context) override;
    sf::FloatRect GetBounds() const override;

    bool GetIsClosed() const;
    DoorSide GetDoorSide() const;
    void SetIsClosed(bool isClosed);
};

#endif // SFML_TEST_METALDOOR_HPP
