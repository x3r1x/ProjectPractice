//
// Created by x3r1x on 12/13/26.
//

#ifndef SFML_TEST_METALDOOR_HPP
#define SFML_TEST_METALDOOR_HPP
#include <cstdint>

enum class DoorSide: uint8_t
{
    Left = 0,
    Front = 1,
    Right = 2,
    NoDoor
};

class MetalDoor
{
    bool m_isClosed = false;
    DoorSide m_side;

public:
    MetalDoor(DoorSide side);

    bool GetIsClosed() const;
    DoorSide GetDoorSide() const;
    void SetIsClosed(bool isClosed);
};

#endif // SFML_TEST_METALDOOR_HPP
