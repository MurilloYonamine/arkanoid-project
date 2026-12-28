// Author: Murillo Yonamine
// Date: 27/12/2026

#include "brick.h"
#include "config.h"
#include <raymath.h>
#include <iostream>

Brick::Brick(float x, float y) {
	m_Position.x = x;
	m_Position.y = y;

	// Collisions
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
}

void Brick::Reset() {
	m_IsActive = true;
}

void Brick::DrawDebug() const {
	if (!m_IsActive) return;

	float scale = static_cast<float>(Config::SCREEN_SCALE);

	DrawRectangleLinesEx(
		{ m_Position.x * scale, m_Position.y * scale, m_Collision.width * scale, m_Collision.height * scale },
		1.0f,
		YELLOW
	);
}
