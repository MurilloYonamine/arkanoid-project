// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once

namespace Config {
    inline constexpr int SCREEN_WIDTH = 224;
    inline constexpr int SCREEN_HEIGHT = 256;
	inline constexpr int SCREEN_SCALE = 3; // x = 672 / y = 768

    inline constexpr int WINDOW_WIDTH = SCREEN_WIDTH * SCREEN_SCALE;
    inline constexpr int WINDOW_HEIGHT = SCREEN_HEIGHT * SCREEN_SCALE;
}