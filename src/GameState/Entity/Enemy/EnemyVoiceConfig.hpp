//
// Created by x3r1x on 12/10/26.
//

#pragma once

#include <optional>
#include <string>
#include <vector>

struct EnemyVoiceLine
{
    std::string path;
    float delayBeforeSeconds;
};

struct EnemyVoiceConfig
{
    static constexpr float DEFAULT_MIN_DISTANCE_IN_TILES = 3.f;

    std::vector<EnemyVoiceLine> lines;
    float minDistanceInTiles = DEFAULT_MIN_DISTANCE_IN_TILES;
    std::optional<float> repeatDelaySeconds;
};
