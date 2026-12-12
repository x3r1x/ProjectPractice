#pragma once

namespace NewspaperConstants
{
inline constexpr auto GAME_START_SPRITE_PATH = "../assets/png/GameStart.png";
inline constexpr auto BAD_ENDING_SPRITE_PATH = "../assets/png/BadEnding.png";
inline constexpr auto GOOD_ENDING_SPRITE_PATH = "../assets/png/GoodEnding.png";

inline constexpr auto GAME_START_MUSIC_PATH = "../assets/ost/Start Game.mp3";
inline constexpr auto BASIC_ENDING_MUSIC_PATH = "../assets/ost/Basic Ending.mp3";
inline constexpr auto GOOD_ENDING_MUSIC_PATH = "../assets/ost/Good Ending.mp3";

inline constexpr float FADE_DURATION = 1.4f;
inline constexpr float CONTINUE_DELAY = 3.f;
inline constexpr float FLICKER_INTERVAL = 2.3f;

inline constexpr float FIRST_DIP_TIME = 0.85f;
inline constexpr float FIRST_DIP_HALF_WIDTH = 0.09f;
inline constexpr float FIRST_DIP_INTENSITY = 0.16f;

inline constexpr float SECOND_DIP_TIME = 1.07f;
inline constexpr float SECOND_DIP_HALF_WIDTH = 0.06f;
inline constexpr float SECOND_DIP_INTENSITY = 0.10f;
}
