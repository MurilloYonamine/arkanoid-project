// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include <cstdint>
#include <memory>
#include "raylib.h"
#include "player.h"

class Game {

public:
	Game();
	~Game() = default;

	void Start();

private:
	static constexpr uint16_t SCREEN_WIDTH = 224;
	static constexpr uint16_t SCREEN_HEIGHT = 256;
	static constexpr uint16_t SCREEN_SCALE = 3;
	static constexpr int WINDOW_WIDTH = SCREEN_WIDTH * SCREEN_SCALE;
	static constexpr int WINDOW_HEIGHT = SCREEN_HEIGHT * SCREEN_SCALE;

	static constexpr Color m_BackgroundColor = { 30, 30, 30, 255 };

	Player m_Player;
};