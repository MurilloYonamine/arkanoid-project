// Author: Murillo Yonamine
// Date: 27/12/2026

#include "game.h"

Game::Game() {
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Arkanoid Project");
	m_Player.Init();
	SetTargetFPS(60);
}

void Game::Start() {
	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(m_BackgroundColor);

		// === Draw ===
		m_Player.Draw();

		// === Update ===
		m_Player.Update();

		EndDrawing();
	}

	CloseWindow();
}
