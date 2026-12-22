//
// Created by x3r1x on 10/28/26.
//

#ifndef SFML_TEST_TILETYPR_H
#define SFML_TEST_TILETYPR_H

#pragma once
#include <cstdint>

enum class TileType : uint8_t
{
    Empty = 0,
    Solid = 1,
    Platform = 2,
    CollectedNote = 3,
    SpecialKey = 4,
    LeverOff = 5,
    LeverOn = 6,
    Note = 7,
    Key = 8,
    CollectedKey = 9,
    LeftDoorClosed = 10,
    RightDoorClosed = 11,
    LeftDoorOpen = 12,
    RightDoorOpen = 13
};

static bool IsInteractable(const TileType type)
{
    return type == TileType::Note || type == TileType::Key || type == TileType::SpecialKey ||
           type == TileType::LeverOff || type == TileType::LeverOn ||
           type == TileType::LeftDoorClosed ||
           type == TileType::RightDoorClosed || type == TileType::LeftDoorOpen ||
           type == TileType::RightDoorOpen;
}

static bool IsBumpable(const TileType type)
{
    return type == TileType::Solid || type == TileType::Platform;
}

#endif // SFML_TEST_TILETYPR_H
