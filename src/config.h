// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include <vector>

namespace Config {
    inline constexpr int SCREEN_WIDTH = 224;
    inline constexpr int SCREEN_HEIGHT = 256;
	inline constexpr int SCREEN_SCALE = 3; // x = 672 / y = 768

    inline constexpr int WINDOW_WIDTH = SCREEN_WIDTH * SCREEN_SCALE;
    inline constexpr int WINDOW_HEIGHT = SCREEN_HEIGHT * SCREEN_SCALE;
}

namespace Map {
	// 14 rows and 5 columns
	// 1 == brick / 0 == empty
	inline std::vector<std::vector<bool>> Map{
		{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
		{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
	};
};