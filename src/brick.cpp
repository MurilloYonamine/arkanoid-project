// Author: Murillo Yonamine
// Date: 27/12/2026

#include "brick.h"
#include "config.h"
#include <raymath.h>
#include <iostream>

void Brick::Init() {
	m_Position.x = static_cast<float>(Config::SCREEN_WIDTH) / 2 - SIZE.x / 2;
	m_Position.y = static_cast<float>(Config::SCREEN_HEIGHT) / 4 - SIZE.y / 2;

	m_Collision.width = SIZE.x;
	m_Collision.height = SIZE.y;

	m_Collision.x = m_Position.x;
	m_Collision.y = m_Position.y;

	m_IsActive = true;
}

void Brick::Draw() const {
	if (m_IsActive) {
		DrawRectangleV(m_Position, SIZE, m_Color);
	}
}

void Brick::Disable() {
	m_IsActive = false;
	m_Collision.width = 0;
	m_Collision.height = 0;
}

void Brick::Reset() {
	m_IsActive = true;
	m_Collision.width = SIZE.x;
	m_Collision.height = SIZE.y;
}

void Brick::DrawDebug(int x, int y, int textSize) const {
	if (!m_IsActive) return;

	float scale = static_cast<float>(Config::SCREEN_SCALE);
	Vector2 position = Vector2Scale(m_Position, scale);
	DrawRectangleLinesEx(
		{ position.x, position.y, SIZE.x * scale, SIZE.y * scale },
		1.0f,
		YELLOW
	);
}
