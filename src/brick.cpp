// Author: Murillo Yonamine
// Date: 27/12/2026

#include "brick.h"
#include "config.h"
#include <raymath.h>
#include <iostream>

Brick::Brick(float x, float y) {
	m_Position.x = static_cast<float>(x) * Config::SCREEN_SCALE;
	m_Position.y = static_cast<float>(y) * Config::SCREEN_SCALE;

	// Collisions
	m_Collision.width = SIZE.x * Config::SCREEN_SCALE;
	m_Collision.height = SIZE.y * Config::SCREEN_SCALE;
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

	DrawRectangleLinesEx(
		{ m_Position.x, m_Position.y, m_Collision.width, m_Collision.height },
		1.0f,
		YELLOW
	);
}
