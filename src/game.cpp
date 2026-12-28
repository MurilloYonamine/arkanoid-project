// Author: Murillo Yonamine
// Date: 27/12/2026

#include "game.h"
#include "config.h"

Game::Game() : m_Ball(m_Player) {
	InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "Arkanoid Project");

	m_RenderTarget = LoadRenderTexture(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT);
	SetTextureFilter(m_RenderTarget.texture, TEXTURE_FILTER_POINT);

	m_Player.Init();
	m_Ball.Init();

	SetTargetFPS(60);
}

Game::~Game() {
	UnloadRenderTexture(m_RenderTarget);
	CloseWindow();
}

void Game::Start() {
	while (!WindowShouldClose())
	{
		if (IsKeyPressed(KEY_R)) {
			Reset();
		}

		// === Update ===
		m_Player.Update();
		m_Ball.Update();

		BeginTextureMode(m_RenderTarget);

			ClearBackground(m_BackgroundColor);

			// === Draw ===
			m_Player.Draw();
			m_Ball.Draw();

		EndTextureMode();

		BeginDrawing();

			ClearBackground(BLACK);

			DrawTexturePro(
				m_RenderTarget.texture,
				{ 0, 0, Config::SCREEN_WIDTH, -Config::SCREEN_HEIGHT },
				{ 0, 0, Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT },
				{ 0, 0 },
				0.0f,
				WHITE
			);

			DrawFPS(10, 10);

		EndDrawing();
	}
}

void Game::Reset() {
	m_Player.Reset();
	m_Ball.Reset();
}