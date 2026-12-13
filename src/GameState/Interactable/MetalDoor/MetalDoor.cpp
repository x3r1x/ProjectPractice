//
// Created by x3r1x on 12/13/26.
//

#include "MetalDoor.hpp"

MetalDoor::MetalDoor(const DoorSide side)
{
    m_side = side;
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
