// Author: Murillo Yonamine
// Date: 27/12/2026

#include "player.h"
#include "config.h"

#include <iostream>
#include <raymath.h>

void Player::Init() {
	SetInitialPosition();

	m_Collision.width = SIZE.x;
	m_Collision.height = SIZE.y;
}

void Player::Draw() const {
	DrawRectangleV(m_Position, SIZE, m_Color);
}

void Player::Update() {
	Move();
}

void Player::Reset() {
	SetInitialPosition();
}

void Player::Move() {
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
		if (m_Position.x > 0)
		{
			m_Position.x -= m_Speed;
		}
		else {
			m_Position.x = 0;
		}
	}

	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
		if (m_Position.x < Config::SCREEN_WIDTH - SIZE.x)
		{
			m_Position.x += m_Speed;
		}
		else {
			m_Position.x = Config::SCREEN_WIDTH - SIZE.x;
		}
	}

	UpdateCollisionPosition();
}


void Player::DrawDebug(int x, int y, int textSize) const {
	float scale = static_cast<float>(Config::SCREEN_SCALE);
	Vector2 position = Vector2Scale(m_Position, scale);
	DrawRectangleLinesEx(
		{ position.x, position.y, SIZE.x * scale, SIZE.y * scale },
		1.0f,
		LIME
	);
	
	DrawText(
		TextFormat("Player Position: %.2f", m_Position.x),
		x, y, textSize, LIME
	);
}

void Player::UpdateCollisionPosition() {
	m_Collision.x = m_Position.x;
	m_Collision.y = m_Position.y;
}

void Player::SetInitialPosition() {
	float screenWidth = Config::SCREEN_WIDTH;
	float screenHeight = Config::SCREEN_HEIGHT;

	constexpr float offsetY = 10.0f;

	m_Position.x = (screenWidth - SIZE.x) / 2.0f;
	m_Position.y = screenHeight - SIZE.y - offsetY;

	UpdateCollisionPosition();
}