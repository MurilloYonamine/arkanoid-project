// Author: Murillo Yonamine
// Date: 27/12/2026

#include "game.h"
#include "config.h"
#include <iostream>

Game::Game() : m_Ball(m_Player, m_Bricks), m_Menu(m_StateManager) {
	InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "Arkanoid Project");
	SetExitKey(KEY_NULL);

	m_RenderTarget = LoadRenderTexture(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT);
	SetTextureFilter(m_RenderTarget.texture, TEXTURE_FILTER_POINT);

	SetTargetFPS(60);
	Start();
}

Game::~Game() {
	UnloadRenderTexture(m_RenderTarget);
	CloseWindow();
}

void Game::Start() {
	m_StateManager.ChangeState(GameState::Playing);

	m_Player.Init();
	m_Ball.Init();

	DrawMap();
}

void Game::Update() {
	while (!WindowShouldClose() && m_StateManager.GetState() != GameState::Exit)
	{
		HandleInput();

		// === Update ===
		if (m_StateManager.GetState() == GameState::Playing) {
			m_Player.Update();
			m_Ball.Update();
		}

		Draw();
	}
}

void Game::HandleInput() {
	// === Input ===
	if (IsKeyPressed(KEY_R)) {
		Reset();
	}

	if (IsKeyPressed(KEY_F1)) {
		m_ShowDebug = !m_ShowDebug;
	}

	if (IsKeyPressed(KEY_ESCAPE)) {
		if (GameState::Playing == m_StateManager.GetState())
		{
			m_StateManager.ChangeState(GameState::MainMenu);
		}
		else
		{
			m_StateManager.ChangeState(GameState::Playing);
			m_Menu.ChangeState(m_Menu.GetMenuMain());
		}
	}
}

void Game::Draw() {
	BeginTextureMode(m_RenderTarget);

		ClearBackground(m_BackgroundColor);

		// === Draw ===
		m_Player.Draw();
		m_Ball.Draw();

		for (Brick & brick : m_Bricks) {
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
				brick.DrawDebug();
			}
		}

		if (m_StateManager.GetState() == GameState::MainMenu) {
			m_Menu.Draw();
		}

	EndDrawing();
}

void Game::Reset() {
	m_Player.Reset();
	m_Ball.Reset();

	for (Brick & brick : m_Bricks) {
		brick.Reset();
	}
}

void Game::DrawMap() {
	// Brick Size: 14 x 4 / Map size: 14 rows and 5 columns / Window Size: 224 x 256
	Vector2 startPosition = { 4, 4 };
	Vector2 offset = { 3, 3 };
	Vector2 brickSize = Brick::SIZE;

	const auto & map = Map::Map;
	for (size_t row = 0; row < map.size(); row++) {
		for (size_t col = 0; col < map[row].size(); col++) {
			if (map[row][col] == 0)
			{
				offset.x += brickSize.x + 1;
				continue;
			}

			Brick newBrick(startPosition.x + offset.x, startPosition.y + offset.y);
			m_Bricks.push_back(newBrick);

			offset.x += brickSize.x + 1;
		}
		offset.x = 3; // reset x offset for the next row
		offset.y += Brick::SIZE.y + 2; // move down for the next row
	}
}
