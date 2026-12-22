//
// Created by x3r1x on 12/23/26.
//

#include "Lever.hpp"

#include "../../Entity/Map/Map.hpp"

void Lever::Interact(InteractionContext &context)
{
    const auto position = GetPosition();
    const auto center = GetBounds().getCenter();
    const bool isOn = context.map.GetTile(center.x, center.y) == TileType::LeverOn;
    context.map.SetTile(position.x, position.y, isOn ? TileType::LeverOff : TileType::LeverOn);
}
