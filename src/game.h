// Author: Murillo Yonamine
// Date: 27/12/2026

#pragma once
#include <cstdint>
#include <memory>
#include <vector>

#include "raylib.h"

#include "game_state.h"

#include "player.h"
#include "ball.h"
#include "brick.h"
#include "menu.h"

class Game {

public:
	Game();
	~Game();

	void Start();
	void Update();
	void Reset();

private:
	static constexpr Color m_BackgroundColor = { 30, 30, 30, 255 };

	bool m_ShowDebug = false;

	RenderTexture2D m_RenderTarget;
	GameStateManager m_StateManager;

	Menu m_Menu;
	Player m_Player;
	Ball m_Ball;
	std::vector<Brick> m_Bricks;

	void HandleInput();
	void Draw();
	void DrawMap();
};