// Author: Murillo Yonamine
// Date: 27/12/2026

#include "game.h"
#include "config.h"

Game::Game() : m_Ball(m_Player, m_Bricks) {
	InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "Arkanoid Project");

	m_RenderTarget = LoadRenderTexture(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT);
	SetTextureFilter(m_RenderTarget.texture, TEXTURE_FILTER_POINT);

	m_Player.Init();
	m_Ball.Init();

	auto brick = Brick();
	m_Bricks.push_back(brick);

	for (Brick& brick : m_Bricks) {
		brick.Init();
	}

	SetTargetFPS(60);
}

Game::~Game() {
	UnloadRenderTexture(m_RenderTarget);
	CloseWindow();
}

void Game::Start() {
	while (!WindowShouldClose())
	{
		// === Input ===
		if (IsKeyPressed(KEY_R)) {
			Reset();
		}

		if (IsKeyPressed(KEY_F1)) {
			m_ShowDebug = !m_ShowDebug;
		}

		// === Update ===
		m_Player.Update();
		m_Ball.Update();
		for (Brick& brick : m_Bricks) {
			m_Ball.CheckBrickCollision();
		}

		BeginTextureMode(m_RenderTarget);

			ClearBackground(m_BackgroundColor);

			// === Draw ===
			m_Player.Draw();
			m_Ball.Draw();

			for (Brick& brick : m_Bricks) {
				brick.Draw();
			}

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

			// === Debug ===
			if (m_ShowDebug) {
				DrawFPS(10, 10);
				m_Ball.DrawDebug(10, 40, 20);
				m_Player.DrawDebug(10, 70, 20);
				for (Brick & brick : m_Bricks) {
					brick.DrawDebug(0, 0 , 0);
				}
			}

		EndDrawing();
	}
}

void Game::Reset() {
	m_Player.Reset();
	m_Ball.Reset();
	
	for (Brick& brick : m_Bricks) {
		brick.Reset();
	}
}